#pragma once
#include "fs.effect.h"

// この提供者を選んだプラットフォームだけが使う。
Wheel_fs_Fs *Disk_create(const char *directory);
void Disk_destroy(Wheel_fs_Fs *disk);
