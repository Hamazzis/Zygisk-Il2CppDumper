//
// Created for Unreal Engine 4 Memory Dumper
//

#ifndef ZYGISK_UE4DUMPER_GAME_H
#define ZYGISK_UE4DUMPER_GAME_H

// Configuration for Unreal Engine 4 games
#define UE4GamePackageName "com.epicgames.ue4game"  // Change this to your target game package name

// UE4 specific memory regions to dump
#define UE4_DUMP_CODE_SEGMENT    1
#define UE4_DUMP_DATA_SEGMENT    1
#define UE4_DUMP_HEAP_SEGMENT    1
#define UE4_DUMP_STACK_SEGMENT   0  // Usually not needed

// UE4 memory dump options
#define UE4_DUMP_FULL_MEMORY     1   // Dump entire process memory
#define UE4_DUMP_SELECTIVE       0   // Dump only specific regions
#define UE4_DUMP_COMPRESSED      1   // Compress dump files to save space

// UE4 specific symbols to look for
#define UE4_ENGINE_SYMBOLS       1   // Look for UE4 engine symbols
#define UE4_GAME_SYMBOLS         1   // Look for game-specific symbols

// Output configuration
#define UE4_DUMP_OUTPUT_DIR      "/data/data/" UE4GamePackageName "/files/"
#define UE4_DUMP_FILENAME        "ue4_memory_dump.bin"
#define UE4_DUMP_MAP_FILENAME    "ue4_memory_map.txt"

#endif //ZYGISK_UE4DUMPER_GAME_H