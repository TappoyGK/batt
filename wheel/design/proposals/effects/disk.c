#include "disk.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Wheel_fs_Fs { char *directory; };

Wheel_fs_Fs *Disk_create(const char *directory) {
    Wheel_fs_Fs *disk = malloc(sizeof *disk);
    if (!disk) abort();
    disk->directory = strdup(directory);
    if (!disk->directory) abort();
    return disk;
}

void Disk_destroy(Wheel_fs_Fs *disk) {
    free(disk->directory);
    free(disk);
}

// 例ではディレクトリ直下のファイル名だけを扱う。
static FILE *openFile(Wheel_fs_Fs *disk, Wheel_fs_Path path, const char *mode) {
    Wheel_Text s = path.as_File;
    if (!s.bytes || memchr(s.data, 0, s.bytes) || memchr(s.data, '/', s.bytes)
        || (s.bytes == 1 && s.data[0] == '.')
        || (s.bytes == 2 && !memcmp(s.data, "..", 2))) {
        errno = EINVAL;
        return NULL;
    }
    size_t n = strlen(disk->directory);
    if (n > SIZE_MAX - 2 || s.bytes > SIZE_MAX - n - 2) abort();
    char *name = malloc(n + 2 + s.bytes);
    if (!name) abort();
    memcpy(name, disk->directory, n);
    name[n] = '/';
    memcpy(name + n + 1, s.data, s.bytes);
    name[n + 1 + s.bytes] = 0;
    FILE *file = fopen(name, mode);
    int error = errno;
    free(name);
    errno = error;
    return file;
}

// 不正な UTF-8、過長列、サロゲート、U+10FFFF を超える値を拒否する。
static bool validText(const unsigned char *s, size_t n) {
    for (size_t i = 0; i < n;) {
        unsigned a = s[i++];
        if (a < 0x80) continue;
        if (a < 0xc2 || a > 0xf4) return false;
        unsigned more = a < 0xe0 ? 1 : a < 0xf0 ? 2 : 3;
        if (n - i < more) return false;
        if ((a == 0xe0 && s[i] < 0xa0) || (a == 0xed && s[i] >= 0xa0)
            || (a == 0xf0 && s[i] < 0x90) || (a == 0xf4 && s[i] >= 0x90)) return false;
        for (unsigned j = 0; j < more; j++)
            if ((s[i++] & 0xc0) != 0x80) return false;
    }
    return true;
}

static Wheel_Text message(Wheel_Allocator *allocator, const char *s) {
    return Wheel_Allocator__copyText(allocator, (Wheel_Text){strlen(s), (const unsigned char *)s});
}

Wheel_fs_ReadResult__Exit Wheel_fs_Fs_readFile(Wheel_Allocator *allocator, Wheel_fs_Fs *self, Wheel_fs_Path path) {
    FILE *file = openFile(self, path, "rb");
    if (!file && errno == ENOENT)
        return (Wheel_fs_ReadResult__Exit){false, true, {.tag = Wheel_fs_ReadResult__Case_NotFound}};
    if (file) {
        long length = fseek(file, 0, SEEK_END) ? -1 : ftell(file);
        if (length >= 0 && !fseek(file, 0, SEEK_SET)) {
            size_t n = (size_t)length;
            unsigned char *data = Wheel_Allocator__alloc(allocator, n, 1);
            bool ok = (!n || fread(data, 1, n, file) == n) && getc(file) == EOF && !ferror(file);
            if (!fclose(file) && ok && validText(data, n))
                return (Wheel_fs_ReadResult__Exit){false, true,
                    {Wheel_fs_ReadResult__Case_Data, .as_Data = {n, data}}};
        } else {
            fclose(file);
        }
    }
    return (Wheel_fs_ReadResult__Exit){true, true,
        {Wheel_fs_ReadResult__Case_ReadError, .as_ReadError = message(allocator, "read failed")}};
}

Wheel_fs_WriteResult__Exit Wheel_fs_Fs_writeFile(Wheel_Allocator *allocator, Wheel_fs_Fs *self,
                                                 Wheel_fs_Path path, Wheel_Text text) {
    FILE *file = openFile(self, path, "wb");
    if (file) {
        bool ok = !text.bytes || fwrite(text.data, 1, text.bytes, file) == text.bytes;
        if (!fclose(file) && ok)
            return (Wheel_fs_WriteResult__Exit){false, true, {.tag = Wheel_fs_WriteResult__Case_Saved}};
    }
    return (Wheel_fs_WriteResult__Exit){true, true,
        {Wheel_fs_WriteResult__Case_WriteError, .as_WriteError = message(allocator, "write failed")}};
}
