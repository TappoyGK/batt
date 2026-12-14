#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE
#include <batt_cli.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

struct BattCli {
    FILE *out;
    FILE *err;
};

int batt_cli_start(BattCtx *ctx, int argc, char **argv) {
    BattCli io = {stdout, stderr};
    size_t len = argc > 1 ? (size_t)(argc - 1) : 0;
    BattText *args = batt_alloc(ctx, len, sizeof(BattText));
    for (size_t i = 0; i < len; i++) {
        const char *arg = argv[i + 1];
        args[i] = (BattText){(const uint8_t *)arg, strlen(arg)};
        if (!batt_utf8_check(args[i].data, args[i].len)) {
            fputs("batt: argument is not valid UTF-8\n", io.err);
            return 1;
        }
    }
    return batt_main(ctx, &io, (BattArgs){args, len});
}

enum { OK, INVALID_PATH, INVALID_UTF8, IO, SPAWN, WAIT, INVALID_ARGUMENT };

static char *cstring(BattCtx *ctx, BattText value, const char *suffix) {
    size_t n = strlen(suffix)+1;
    if (value.len > SIZE_MAX-n || (value.len && memchr(value.data,0,value.len))) return NULL;
    char *s = batt_alloc(ctx,value.len+n,1);
    if (value.len) memcpy(s,value.data,value.len);
    memcpy(s+value.len,suffix,n);
    return s;
}

uint8_t batt_read(BattCtx *ctx,BattCli *io,BattText path,bool text,BattSlice *out) {
    (void)io;
    char *name = cstring(ctx,path,"");
    if (!name) return INVALID_PATH;
    FILE *f = fopen(name,"rb");
    if (!f) return IO;
    size_t cap=4096,n=0;
    uint8_t *data=batt_alloc(ctx,cap,1);
    for (;;) {
        size_t got=fread(data+n,1,cap-n,f);
        n+=got;
        if (!got) break;
        if (n==cap) {
            if (cap>SIZE_MAX/2) { fclose(f); return IO; }
            cap*=2;
            uint8_t *more=batt_alloc(ctx,cap,1);
            memcpy(more,data,n);
            data=more;
        }
    }
    int failed=ferror(f);
    if (fclose(f) || failed) return IO;
    if (text && !batt_utf8_check(data,n)) return INVALID_UTF8;
    *out=(BattSlice){data,n};
    return OK;
}

uint8_t batt_write(BattCtx *ctx,BattCli *io,BattText path,BattSlice bytes) {
    (void)io;
    char *name=cstring(ctx,path,"");
    char *tmp=cstring(ctx,path,".batt-XXXXXX");
    if (!name || !tmp) return INVALID_PATH;
    int fd=mkstemp(tmp);
    if (fd<0) return IO;
    size_t at=0;
    while (at<bytes.len) {
        ssize_t n=write(fd,(uint8_t*)bytes.data+at,bytes.len-at);
        if (n<0 && errno==EINTR) continue;
        if (n<=0) break;
        at+=(size_t)n;
    }
    if (close(fd) || at!=bytes.len || rename(tmp,name)) {
        unlink(tmp);
        return IO;
    }
    return OK;
}

uint8_t batt_print(BattCli *io,bool error,BattText text) {
    FILE *f=error?io->err:io->out;
    if (text.len && fwrite(text.data,1,text.len,f)!=text.len) return IO;
    return fflush(f)?IO:OK;
}

uint8_t batt_replace(BattCtx *ctx,BattCli *io,BattText from,BattText to) {
    (void)io;
    char *a=cstring(ctx,from,""), *b=cstring(ctx,to,"");
    if (!a || !b) return INVALID_PATH;
    return rename(a,b)?IO:OK;
}

uint8_t batt_temp_dir(BattCtx *ctx,BattCli *io,BattText parent,BattText *out) {
    (void)io;
    char *s=cstring(ctx,parent,"/.batt-XXXXXX");
    if (!s) return INVALID_PATH;
    if (!mkdtemp(s)) return IO;
    *out=(BattText){(const uint8_t*)s,strlen(s)};
    return OK;
}

uint8_t batt_remove(BattCtx *ctx,BattCli *io,BattText path) {
    (void)io;
    char *s=cstring(ctx,path,"");
    if (!s) return INVALID_PATH;
    return remove(s)?IO:OK;
}

uint8_t batt_list_dir(BattCtx *ctx,BattCli *io,BattText path,BattSlice *out) {
    (void)io;
    char *s=cstring(ctx,path,"");
    if (!s) return INVALID_PATH;
    DIR *dir=opendir(s);
    if (!dir) return IO;
    size_t cap=16,n=0;
    BattEntry *items=batt_alloc(ctx,cap,sizeof(*items));
    uint8_t error=OK;
    for (;;) {
        errno=0;
        struct dirent *e=readdir(dir);
        if (!e) { if (errno) error=IO; break; }
        if (!strcmp(e->d_name,".") || !strcmp(e->d_name,"..")) continue;
        size_t len=strlen(e->d_name);
        if (!batt_utf8_check((uint8_t*)e->d_name,len)) { error=INVALID_UTF8; break; }
        struct stat st;
        if (fstatat(dirfd(dir),e->d_name,&st,AT_SYMLINK_NOFOLLOW)) { error=IO; break; }
        if (n==cap) {
            cap*=2;
            BattEntry *more=batt_alloc(ctx,cap,sizeof(*items));
            memcpy(more,items,n*sizeof(*items));
            items=more;
        }
        uint8_t *copy=batt_alloc(ctx,len,1);
        memcpy(copy,e->d_name,len);
        uint8_t kind=S_ISREG(st.st_mode)?0:S_ISDIR(st.st_mode)?1:S_ISLNK(st.st_mode)?2:3;
        items[n++]=(BattEntry){{copy,len},kind};
    }
    if (closedir(dir) || error) return error?error:IO;
    *out=(BattSlice){items,n};
    return OK;
}

extern char **environ;
/* posix_spawnp が ENOEXEC のときにシェルを起動する環境でも再試行させない。 */
static int spawn_exact(BattCtx *ctx,pid_t *pid,char **argv) {
    const char *name=argv[0];
    if (strchr(name,'/')) return posix_spawn(pid,name,NULL,NULL,argv,environ);
    const char *path=getenv("PATH");
    if (!path) return ENOENT;
    size_t length=strlen(name);
    size_t size=strlen(path);
    if (size>SIZE_MAX-length-2) return ENAMETOOLONG;
    char *candidate=batt_alloc(ctx,size+length+2,1);
    for (;;) {
        const char *end=strchr(path,':');
        size_t n=end?(size_t)(end-path):strlen(path);
        if (n) {
            memcpy(candidate,path,n);
            candidate[n++]='/';
        }
        memcpy(candidate+n,name,length+1);
        int rc=posix_spawn(pid,candidate,NULL,NULL,argv,environ);
        if (!end || (rc!=ENOENT && rc!=ENOTDIR && rc!=EACCES)) return rc;
        path=end+1;
    }
}

uint8_t batt_run(BattCtx *ctx,BattCli *io,BattText program,BattSlice args,BattExit *out) {
    (void)io;
    if (args.len>SIZE_MAX-2) return INVALID_ARGUMENT;
    char **v=batt_alloc(ctx,args.len+2,sizeof(char*));
    v[0]=cstring(ctx,program,"");
    if (!v[0] || !*v[0]) return INVALID_ARGUMENT;
    for (size_t i=0;i<args.len;i++) {
        v[i+1]=cstring(ctx,((BattText*)args.data)[i],"");
        if (!v[i+1]) return INVALID_ARGUMENT;
    }
    v[args.len+1]=NULL;
    pid_t pid;
    if (spawn_exact(ctx,&pid,v)) return SPAWN;
    int status;
    while (waitpid(pid,&status,0)<0) if (errno!=EINTR) return WAIT;
    if (WIFEXITED(status)) *out=(BattExit){0,(uint8_t)WEXITSTATUS(status)};
    else if (WIFSIGNALED(status)) *out=(BattExit){1,(uint8_t)WTERMSIG(status)};
    else return WAIT;
    return OK;
}
