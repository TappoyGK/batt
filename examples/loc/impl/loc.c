#include "loc.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct batt_Cli {
    int argc;
    char **argv;
};

struct batt_Fs {
    uint8_t *buf;
    size_t len;
    batt_FsStatus status;
};

batt_ArgCount batt_Cli_arg_count(const batt_Cli *cli) {
    return cli->argc > 1 ? (batt_ArgCount)(cli->argc - 1) : 0;
}

batt_text batt_Cli_arg(const batt_Cli *cli, batt_ArgIndex index) {
    if (index < 0 || index >= batt_Cli_arg_count(cli)) {
        static const uint8_t empty[] = "";
        return (batt_text){ .ptr = empty, .len = 0 };
    }
    const char *s = cli->argv[index + 1];
    return (batt_text){
        .ptr = (const uint8_t *)s,
        .len = strlen(s),
    };
}

void batt_Cli_print_line_count(batt_Cli *cli, batt_LineCount count, batt_text label) {
    (void)cli;
    printf("%8" PRId64 " ", count);
    if (label.len > 0) {
        fwrite(label.ptr, 1, label.len, stdout);
    }
    fputc('\n', stdout);
}

void batt_Cli_eprintln(batt_Cli *cli, batt_text line) {
    (void)cli;
    if (line.len > 0) {
        fwrite(line.ptr, 1, line.len, stderr);
    }
    fputc('\n', stderr);
}

batt_text batt_Fs_read_file(batt_Fs *fs, batt_text path) {
    free(fs->buf);
    fs->buf = NULL;
    fs->len = 0;

    char *cpath = malloc(path.len + 1);
    if (cpath == NULL) {
        fs->status = batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }
    if (path.len > 0) {
        memcpy(cpath, path.ptr, path.len);
    }
    cpath[path.len] = '\0';

    FILE *fp = fopen(cpath, "rb");
    free(cpath);
    if (fp == NULL) {
        fs->status = (errno == ENOENT) ? batt_FsStatus_NotFound : batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }

    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        fs->status = batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }
    long size = ftell(fp);
    if (size < 0 || fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        fs->status = batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }

    if (size == 0) {
        fclose(fp);
        fs->status = batt_FsStatus_Ok;
        static const uint8_t empty[] = "";
        return (batt_text){ .ptr = empty, .len = 0 };
    }

    uint8_t *buf = malloc((size_t)size);
    if (buf == NULL) {
        fclose(fp);
        fs->status = batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }
    size_t nread = fread(buf, 1, (size_t)size, fp);
    fclose(fp);
    if (nread != (size_t)size) {
        free(buf);
        fs->status = batt_FsStatus_IoError;
        return (batt_text){ .ptr = NULL, .len = 0 };
    }

    fs->buf = buf;
    fs->len = nread;
    fs->status = batt_FsStatus_Ok;
    return (batt_text){ .ptr = fs->buf, .len = fs->len };
}

batt_FsStatus batt_Fs_status(const batt_Fs *fs) {
    return fs->status;
}

int main(int argc, char **argv) {
    batt_Cli cli = { .argc = argc, .argv = argv };
    batt_Fs fs = { .buf = NULL, .len = 0, .status = batt_FsStatus_Ok };
    batt_LocStatus status = batt_loc_main(&cli, &fs);
    free(fs.buf);
    return (int)status;
}
