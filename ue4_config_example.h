//
// UE4 Dumper Configuration Example
// Copy this file to module/src/main/cpp/ue4_game.h and modify for your target game
//

#ifndef ZYGISK_UE4DUMPER_GAME_H
#define ZYGISK_UE4DUMPER_GAME_H

// ============================================================================
// GAME CONFIGURATION
// ============================================================================

// Change this to your target game package name
// Examples:
// #define UE4GamePackageName "com.epicgames.fortnite"     // Fortnite
// #define UE4GamePackageName "com.pubg.imobile"          // PUBG Mobile
// #define UE4GamePackageName "com.tencent.ig"            // PUBG Mobile (Tencent)
// #define UE4GamePackageName "com.activision.callofduty" // Call of Duty Mobile
#define UE4GamePackageName "com.epicgames.ue4game"

// ============================================================================
// MEMORY REGION CONFIGURATION
// ============================================================================

// Which memory regions to dump
#define UE4_DUMP_CODE_SEGMENT    1   // Dump executable code segments
#define UE4_DUMP_DATA_SEGMENT    1   // Dump data segments (variables, constants)
#define UE4_DUMP_HEAP_SEGMENT    1   // Dump heap memory (dynamic allocations)
#define UE4_DUMP_STACK_SEGMENT   0   // Dump stack memory (usually not needed)

// ============================================================================
// DUMP OPTIONS
// ============================================================================

// Memory dump strategy
#define UE4_DUMP_FULL_MEMORY     1   // Dump entire process memory (recommended)
#define UE4_DUMP_SELECTIVE       0   // Dump only specific regions (if FULL_MEMORY=0)

// File compression
#define UE4_DUMP_COMPRESSED      1   // Compress dump files to save space

// ============================================================================
// SYMBOL DETECTION
// ============================================================================

// Look for UE4 engine symbols
#define UE4_ENGINE_SYMBOLS       1   // Detect UE4 engine libraries

// Look for game-specific symbols
#define UE4_GAME_SYMBOLS         1   // Detect game-specific libraries

// ============================================================================
// OUTPUT CONFIGURATION
// ============================================================================

// Output directory (relative to game data directory)
#define UE4_DUMP_OUTPUT_DIR      "/data/data/" UE4GamePackageName "/files/"

// Output filenames
#define UE4_DUMP_FILENAME        "ue4_memory_dump.bin"
#define UE4_DUMP_MAP_FILENAME    "ue4_memory_map.txt"

// ============================================================================
// ADVANCED CONFIGURATION
// ============================================================================

// Memory reading chunk size (in bytes)
// Larger chunks = faster dumping, but may cause issues with large regions
#define UE4_CHUNK_SIZE           (1024 * 1024)  // 1MB chunks

// Maximum memory region size to dump (in bytes)
// Set to 0 for no limit
#define UE4_MAX_REGION_SIZE      0

// Wait time before starting dump (in seconds)
#define UE4_INIT_WAIT_TIME       3

// Maximum time to wait for UE4 libraries (in seconds)
#define UE4_LIB_WAIT_TIME        30

// ============================================================================
// DEBUG CONFIGURATION
// ============================================================================

// Enable debug logging
#define UE4_DEBUG_LOGGING        0   // Set to 1 for verbose logging

// Log memory region details
#define UE4_LOG_REGIONS          1   // Log each memory region being dumped

// Log compression statistics
#define UE4_LOG_COMPRESSION      1   // Log compression ratios

#endif //ZYGISK_UE4DUMPER_GAME_H