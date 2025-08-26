//
// Created by Perfare on 2020/7/4.
//

#ifndef ZYGISK_UE4DUMPER_HACK_H
#define ZYGISK_UE4DUMPER_HACK_H

#include <stddef.h>

void hack_prepare(const char *game_data_dir, void *data, size_t length);
void hack_start(const char *game_data_dir);

#endif //ZYGISK_UE4DUMPER_HACK_H
