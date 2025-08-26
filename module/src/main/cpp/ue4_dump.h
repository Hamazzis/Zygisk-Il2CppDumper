//
// Created for Unreal Engine 4 Memory Dumper
//

#ifndef ZYGISK_UE4DUMPER_UE4_DUMP_H
#define ZYGISK_UE4DUMPER_UE4_DUMP_H

#include <cstdint>
#include <string>
#include <vector>

// UE4 Memory Region structure
struct UE4MemoryRegion {
    uintptr_t start_address;
    uintptr_t end_address;
    size_t size;
    int protection;
    std::string name;
    bool is_readable;
    bool is_writable;
    bool is_executable;
};

// UE4 Memory Dump structure
struct UE4MemoryDump {
    std::vector<UE4MemoryRegion> regions;
    std::string output_path;
    std::string map_path;
    size_t total_size;
    bool compressed;
};

// Function declarations
void ue4_dump_init();
void ue4_dump_memory(const char* game_data_dir);
bool ue4_scan_memory_regions();
bool ue4_dump_region(const UE4MemoryRegion& region, const std::string& output_path);
bool ue4_write_memory_map(const std::vector<UE4MemoryRegion>& regions, const std::string& map_path);
std::vector<UE4MemoryRegion> ue4_get_memory_regions();
bool ue4_is_ue4_process();
void ue4_compress_dump(const std::string& input_path, const std::string& output_path);

#endif //ZYGISK_UE4DUMPER_UE4_DUMP_H