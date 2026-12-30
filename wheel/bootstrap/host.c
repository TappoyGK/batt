// wheel1 のコマンド。フォルダのファイルを読み、wheel で書いた host の関数に渡し、答えを書く。
// 字句解析、検査、コード生成はここで行わない。
//
//   clang -std=c23 -DWHEEL_HOST -include wheel1.c -o wheel1 host.c
//
// wheel1.c は、このフォルダを emit した C である。wheel/Makefile が種から順に作る。
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

static const unsigned char runtime[] = {
#embed "runtime.c"
};

static const unsigned char searching[] = {
#embed "search.c"
};

static const unsigned char linking[] = {
#embed "app.c"
};

static const char usage[] =
    "usage: wheel1 <command>\n\n"
    "commands:\n"
    "  check [--root <file>]... <dir>  check the package in <dir>, or only these files of it\n"
    "  check --saved <file> <dir>      give the same answer as check <dir>, but check again only what a change\n"
    "                                  since the last accepted check with this <file> can affect; an accepted\n"
    "                                  check replaces <file>\n"
    "  emit [--direct] <dir>           print the package as a C23 program that calls a public function;\n"
    "                                  with --direct, as it is written, without optimization\n"
    "  emit --parts <folder> <dir>     write C23 files to <folder>, one for each module, to compile and link\n"
    "                                  together; a file is written only if it changes, so that make can keep\n"
    "                                  the rest. The folder is for these files only\n"
    "  app [--direct] <dir>            print the package as C23 to compile and link with a platform and\n"
    "                                  the effects it selects, which are written in C\n"
    "  header <file> <dir>             print the C header of a .effect.wh, .tx.wh, .platform.wh or .spec.wh, from\n"
    "                                  it and the public files it uses\n"
    "  search [--direct] <function> <dir>\n"
    "                                  print a C23 program that tries the inputs of one function,\n"
    "                                  given as <module>.<name>, one after another\n"
    "  explain <dir>                   print the way of computing that emit chooses, and the reasons;\n"
    "                                  for an unproven condition, print what is left to show and what is given\n"
    "  help                            print this help\n\n"
    "The exit codes are 0 accept, 1 reject, 2 usage, 3 unsupported,\n"
    "4 for a file that cannot be read or an error in wheel itself.\n";

typedef struct {
    size_t len, size;
    unsigned char *at;
} buffer;

typedef struct {
    size_t len, size;
    char **at;
} list;

static void *grown(void *p, size_t size) {
    p = realloc(p, size);
    if (p == nullptr) wh_stop("out of memory");
    return p;
}

static void put(buffer *b, const void *from, size_t len) {
    if (len == 0) return;
    if (b->size - b->len < len) b->at = grown(b->at, b->size = 2 * (b->len + len));
    memcpy(b->at + b->len, from, len);
    b->len += len;
}

static char *joined(const char *a, const char *b, const char *c) {
    size_t size = strlen(a) + strlen(b) + strlen(c) + 1;
    char *s = grown(nullptr, size);
    snprintf(s, size, "%s%s%s", a, b, c);
    return s;
}

static int unreadable(const char *path) {
    fprintf(stderr, "error: cannot read %s\n", path);
    return 4;
}

static int unwritable(const char *path) {
    fprintf(stderr, "error: cannot write %s\n", path);
    return 4;
}

static int wrong(const char *what, const char *name) {
    fprintf(stderr, "error: %s '%s'\n%s", what, name, usage);
    return 2;
}

static bool ends_with(const char *s, const char *end) {
    size_t n = strlen(s), m = strlen(end);
    return n > m && strcmp(s + n - m, end) == 0;
}

static bool contains(const list *all, const char *s) {
    for (size_t i = 0; i < all->len; i++)
        if (strcmp(all->at[i], s) == 0) return true;
    return false;
}

static void add(list *all, char *s) {
    if (all->len == all->size) all->at = grown(all->at, (all->size = 2 * all->size + 16) * sizeof *all->at);
    all->at[all->len++] = s;
}

// 名前が .wh で終わるファイル。同じ終わり方のフォルダは、分割したモジュールとして中も読む。
static int find(const char *dir, const char *inside, list *files) {
    char *place = joined(dir, "/", inside);
    DIR *d = opendir(place);
    if (d == nullptr) return unreadable(place);
    int status = 0;
    for (struct dirent *e; status == 0 && (e = readdir(d)) != nullptr;) {
        if (e->d_name[0] == '.' || !ends_with(e->d_name, ".wh")) continue;
        char *path = joined(inside, e->d_name, "");
        char *full = joined(dir, "/", path);
        struct stat s;
        if (strchr(path, '\n') != nullptr || stat(full, &s) != 0) status = unreadable(full);
        else if (S_ISDIR(s.st_mode)) status = find(dir, joined(path, "/", ""), files);
        else add(files, path);
    }
    closedir(d);
    return status;
}

static int by_bytes(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

static bool load(const char *path, buffer *out) {
    FILE *f = fopen(path, "rb");
    if (f == nullptr) return false;
    unsigned char part[1 << 16];
    for (size_t n; (n = fread(part, 1, sizeof part, f)) > 0;) put(out, part, n);
    bool ok = !ferror(f);
    fclose(f);
    return ok;
}

static wh_bytes lines(const list *all) {
    buffer b = {};
    for (size_t i = 0; i < all->len; i++) {
        put(&b, all->at[i], strlen(all->at[i]));
        put(&b, "\n", 1);
    }
    return wh_bytes_from(b.at, b.len);
}

// 前に通った版の保存。先頭に、保存したコンパイラを区別する値を置く。続く部分は、長さの行と中身。
// ファイル名の並び、各ファイルの中身、出力の順に並べる。

// 自分の実行ファイルから作る値。読めなければ空で、そのときは保存を使わない。
static buffer self(void) {
    buffer name = {}, all = {}, out = {};
#ifdef __APPLE__
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    name.at = grown(nullptr, name.size = size);
    if (_NSGetExecutablePath((char *)name.at, &size) != 0) return out;
#else
    put(&name, "/proc/self/exe", 15);
#endif
    if (!load((const char *)name.at, &all)) return out;
    uint64_t h = 14695981039346656037u;
    for (size_t i = 0; i < all.len; i++) h = (h ^ all.at[i]) * 1099511628211u;
    char line[64];
    put(&out, line, (size_t)snprintf(line, sizeof line, "wheel saved 2 %016llx %zu\n", (unsigned long long)h, all.len));
    free(all.at);
    return out;
}

static void put_part(buffer *b, const void *from, size_t len) {
    char line[32];
    put(b, line, (size_t)snprintf(line, sizeof line, "%zu\n", len));
    put(b, from, len);
}

static bool take_part(const buffer *b, size_t *i, buffer *out) {
    size_t n = 0, k = *i;
    for (; k < b->len && b->at[k] >= '0' && b->at[k] <= '9'; k++) {
        if (n > b->len) return false;
        n = 10 * n + (size_t)(b->at[k] - '0');
    }
    if (k == *i || k == b->len || b->at[k++] != '\n' || n > b->len - k) return false;
    *out = (buffer){ .len = n, .at = b->at + k };
    *i = k + n;
    return true;
}

typedef struct {
    // names は、作った C のファイル。分けて作ったときだけある。
    buffer paths, out, names;
    wh_files contents;
} version;

// 保存がないか、ほかのコンパイラのものか、壊れていれば、空の版
static version restored(const char *path, const buffer *me) {
    buffer all = {};
    version v = {}, none = {};
    if (me->len == 0 || !load(path, &all) || all.len < me->len || memcmp(all.at, me->at, me->len) != 0) return none;
    size_t i = me->len, count = 0;
    if (!take_part(&all, &i, &v.paths)) return none;
    for (size_t k = 0; k < v.paths.len; k++) count += v.paths.at[k] == '\n';
    for (size_t k = 0; k < count; k++) {
        buffer b;
        if (!take_part(&all, &i, &b)) return none;
        v.contents = wh_files_and(v.contents, wh_bytes_from(b.at, b.len));
    }
    return take_part(&all, &i, &v.out) && (i == all.len || take_part(&all, &i, &v.names)) && i == all.len ? v : none;
}

// 書き終えてから名前を付ける。
static bool save(const char *path, const buffer *b) {
    char *part = joined(path, ".new", "");
    FILE *f = fopen(part, "wb");
    if (f == nullptr) return false;
    bool ok = fwrite(b->at, 1, b->len, f) == b->len;
    ok = fclose(f) == 0 && ok;
    return ok && rename(part, path) == 0;
}

// 分けた C を置くフォルダー。中身が同じファイルは書かないので、更新時刻も変わらない。
static bool same(const char *path, const buffer *b) {
    buffer old = {};
    bool ok = load(path, &old) && old.len == b->len && (b->len == 0 || memcmp(old.at, b->at, b->len) == 0);
    free(old.at);
    return ok;
}

static bool renew(const char *path, const buffer *b) { return same(path, b) || save(path, b); }

static buffer text_of(const wh_char *at, size_t len) {
    buffer b = {};
    char *text = nullptr;
    FILE *f = open_memstream(&text, &b.len);
    if (f == nullptr) wh_stop("out of memory");
    wh_write_text(f, at, len);
    if (fclose(f) != 0) wh_stop("out of memory");
    b.at = (unsigned char *)text;
    return b;
}

// 前に作った C が一つでも欠けていれば、保存を使わない。
static bool is_whole(const char *dir, const version *v) {
    bool ok = true;
    for (size_t i = 0, from = 0; ok && i < v->names.len; i++) {
        if (v->names.at[i] != '\n') continue;
        v->names.at[i] = 0;
        char *path = joined(dir, "/", (const char *)v->names.at + from);
        ok = access(path, R_OK) == 0;
        v->names.at[i] = '\n';
        from = i + 1;
    }
    return ok;
}

// now は、保存の始まりに置く、ソースのファイル
static int parts(const char *dir, wh_bytes paths, wh_files contents, buffer now, const buffer *me, time_t start) {
    if (mkdir(dir, 0777) != 0 && access(dir, W_OK) != 0) return unwritable(dir);
    char *saved = joined(dir, "/", "saved");
    version last = restored(saved, me);
    if (!is_whole(dir, &last)) last = (version){};
    auto e = wheel_host_parts(paths, contents, wh_bytes_from(last.paths.at, last.paths.len), last.contents, wh_bytes_from(last.out.at, last.out.len));
    if (!e.defined) return fputs("error: the name of a file is not UTF-8\n", stderr), 4;
    auto answer = e.value.p0;
    if (answer.p0.small != 0) {
        wh_write_text(stdout, answer.p1.items, answer.p1.len);
        wh_write_text(stderr, answer.p2.items, answer.p2.len);
        return (int)answer.p0.small;
    }
    // 書き終えるまでは、途中のフォルダーを前の版のものと見なさない。
    if (unlink(saved) != 0 && errno != ENOENT) return unwritable(saved);
    list files = {};
    add(&files, "runtime.c");
    if (!renew(joined(dir, "/", "runtime.c"), &(buffer){ .len = sizeof runtime, .at = (unsigned char *)runtime })) return unwritable(dir);
    for (size_t i = 0; i < e.value.p1.len; i++) {
        buffer name = text_of(e.value.p1.items[i].p0.items, e.value.p1.items[i].p0.len), text = text_of(e.value.p1.items[i].p1.items, e.value.p1.items[i].p1.len);
        char *file = joined((char *)name.at, ".c", "");
        if (!renew(joined(dir, "/", file), &text)) return unwritable(joined(dir, "/", file));
        add(&files, file);
        free(text.at);
    }
    for (size_t i = 0; i < e.value.p2.len; i++) add(&files, joined((char *)text_of(e.value.p2.items[i].items, e.value.p2.items[i].len).at, ".c", ""));
    // なくなったモジュールの C
    DIR *d = opendir(dir);
    if (d == nullptr) return unreadable(dir);
    for (struct dirent *x; (x = readdir(d)) != nullptr;)
        if (ends_with(x->d_name, ".c") && !contains(&files, x->d_name)) unlink(joined(dir, "/", x->d_name));
    closedir(d);
    buffer names = {}, out = text_of(answer.p1.items, answer.p1.len);
    for (size_t i = 0; i < files.len; i++) put(&names, files.at[i], strlen(files.at[i])), put(&names, "\n", 1);
    put_part(&now, out.at, out.len);
    put_part(&now, names.at, names.len);
    if (me->len == 0) return 0;
    if (!save(saved, &now)) return unwritable(saved);
    // 時刻を秒で比べる make が、読んだ後に変わったソースを見落とさないように、読み始める前の時刻にする。
    struct timespec before[2] = { { .tv_sec = start - 1 }, { .tv_sec = start - 1 } };
    return utimensat(AT_FDCWD, saved, before, 0) == 0 ? 0 : unwritable(saved);
}

int main(int argc, char **argv) {
    if (argc < 2) return fputs(usage, stderr), 2;
    if (strcmp(argv[1], "help") == 0) return fputs(usage, stdout), 0;
    bool emits = strcmp(argv[1], "emit") == 0;
    bool explains = strcmp(argv[1], "explain") == 0, checks = strcmp(argv[1], "check") == 0;
    bool searches = strcmp(argv[1], "search") == 0, links = strcmp(argv[1], "app") == 0, heads = strcmp(argv[1], "header") == 0;
    if (!links && !heads && !emits && !explains && !checks && !searches) return wrong("unknown command", argv[1]);
    list roots = {}, files = {};
    const time_t start = time(nullptr);
    int i = 2;
    bool direct = (emits || searches || links) && i < argc && strcmp(argv[i], "--direct") == 0;
    i += direct;
    const char *saved = nullptr, *folder = nullptr;
    if (emits && !direct && i + 1 < argc && strcmp(argv[i], "--parts") == 0) folder = argv[i + 1], i += 2;
    if (checks && i + 1 < argc && strcmp(argv[i], "--saved") == 0) saved = argv[i + 1], i += 2;
    for (; checks && saved == nullptr && i + 1 < argc && strcmp(argv[i], "--root") == 0; i += 2) {
        if (!ends_with(argv[i + 1], ".wh") || contains(&roots, argv[i + 1])) return wrong("bad or repeated file", argv[i + 1]);
        add(&roots, argv[i + 1]);
    }
    if (searches && i + 2 == argc && strchr(argv[i], '\n') == nullptr) add(&roots, argv[i++]);
    else if (searches) return wrong("a <function> and one <dir> are needed after", argv[1]);
    if (heads) {
        if (i + 2 != argc) return wrong("one <file> and one <dir> are needed after", argv[1]);
        if (!ends_with(argv[i], ".effect.wh") && !ends_with(argv[i], ".tx.wh") && !ends_with(argv[i], ".platform.wh") && !ends_with(argv[i], ".spec.wh")) return wrong("only a .effect.wh, a .tx.wh, a .platform.wh or a .spec.wh has a header, not", argv[i]);
        add(&roots, argv[i++]);
    }
    if (i + 1 != argc) return wrong("one <dir> is needed after", argv[1]);
    const char *dir = argv[i];
    int status = find(dir, "", &files);
    if (status != 0) return status;
    if (files.len > 0) qsort(files.at, files.len, sizeof *files.at, by_bytes);
    for (size_t k = 0; (checks || heads) && k < roots.len; k++)
        if (!contains(&files, roots.at[k])) return unreadable(joined(dir, "/", roots.at[k]));
    wh_files contents = {};
    const bool keeps = saved != nullptr || folder != nullptr;
    buffer me = !keeps ? (buffer){} : self(), now = {};
    put(&now, me.at, me.len);
    if (keeps) {
        buffer names = {};
        for (size_t k = 0; k < files.len; k++) put(&names, files.at[k], strlen(files.at[k])), put(&names, "\n", 1);
        put_part(&now, names.at, names.len);
    }
    for (size_t k = 0; k < files.len; k++) {
        buffer b = {};
        char *path = joined(dir, "/", files.at[k]);
        if (!load(path, &b)) return unreadable(path);
        contents = wh_files_and(contents, wh_bytes_from(b.at, b.len));
        if (keeps) put_part(&now, b.at, b.len);
    }
    if (folder != nullptr) return parts(folder, lines(&files), contents, now, &me, start);
    if (saved != nullptr) {
        version last = restored(saved, &me);
        auto e = wheel_host_again(lines(&files), contents, wh_bytes_from(last.paths.at, last.paths.len), last.contents, wh_bytes_from(last.out.at, last.out.len));
        if (!e.defined) return fprintf(stderr, "error: the name of a file in %s is not UTF-8\n", dir), 4;
        char *text = nullptr;
        size_t size = 0;
        FILE *f = open_memstream(&text, &size);
        if (f == nullptr) wh_stop("out of memory");
        wh_write_text(f, e.value.p1.items, e.value.p1.len);
        if (fclose(f) != 0) wh_stop("out of memory");
        fwrite(text, 1, size, stdout);
        wh_write_text(stderr, e.value.p2.items, e.value.p2.len);
        put_part(&now, text, size);
        if (e.value.p0.small == 0 && me.len > 0 && !save(saved, &now)) return unwritable(saved);
        return fflush(stdout) == 0 && !ferror(stdout) ? (int)e.value.p0.small : 4;
    }
    auto run = links ? (direct ? wheel_host_appDirect : wheel_host_app) : heads ? wheel_host_header : searches ? (direct ? wheel_host_searchDirect : wheel_host_search) : direct ? wheel_host_direct : emits ? wheel_host_emit : explains ? wheel_host_explain : wheel_host_report;
    auto e = run(lines(&files), contents, lines(&roots));
    if (!e.defined) return fprintf(stderr, "error: the name of a file in %s is not UTF-8\n", dir), 4;
    // host.Answer の項目は宣言した順に status、out、err。
    if (links && e.value.p0.small == 0) printf("#define WHEEL_APP\n");
    if ((emits || searches || links) && e.value.p0.small == 0) fwrite(runtime, 1, sizeof runtime, stdout);
    if (searches && e.value.p0.small == 0) fwrite(searching, 1, sizeof searching, stdout);
    if (links && e.value.p0.small == 0) fwrite(linking, 1, sizeof linking, stdout);
    wh_write_text(stdout, e.value.p1.items, e.value.p1.len);
    wh_write_text(stderr, e.value.p2.items, e.value.p2.len);
    return fflush(stdout) == 0 && !ferror(stdout) ? (int)e.value.p0.small : 4;
}
