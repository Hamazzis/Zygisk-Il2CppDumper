//
// Created for Unreal Engine 4 Memory Dumper
//

#include "ue4_dump.h"
#include "ue4_game.h"
#include "log.h"
#include <fstream>
#include <sstream>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <dlfcn.h>
#include <link.h>
#include <zlib.h>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <chrono>

static std::vector<UE4MemoryRegion> memory_regions;
static bool ue4_dump_initialized = false;

void ue4_dump_init() {
    if (ue4_dump_initialized) {
        return;
    }
    
    LOGI("Initializing UE4 Memory Dumper...");
    ue4_dump_initialized = true;
}

bool ue4_is_ue4_process() {
    // Check for UE4 specific libraries
    void* ue4_handle = dlopen("libUE4.so", RTLD_NOW);
    if (ue4_handle) {
        dlclose(ue4_handle);
        return true;
    }
    
    // Check for common UE4 library names
    const char* ue4_libs[] = {
        "libUE4.so",
        "libUnrealEngine.so",
        "libEngine.so",
        "libCore.so",
        "libCoreUObject.so"
    };
    
    for (const char* lib : ue4_libs) {
        void* handle = dlopen(lib, RTLD_NOW);
        if (handle) {
            dlclose(handle);
            LOGI("Found UE4 library: %s", lib);
            return true;
        }
    }
    
    return false;
}

std::vector<UE4MemoryRegion> ue4_get_memory_regions() {
    std::vector<UE4MemoryRegion> regions;
    
    // Read /proc/self/maps to get memory regions
    std::ifstream maps_file("/proc/self/maps");
    std::string line;
    
    while (std::getline(maps_file, line)) {
        UE4MemoryRegion region;
        std::istringstream iss(line);
        std::string addr_range, perms, offset, dev, inode, pathname;
        
        iss >> addr_range >> perms >> offset >> dev >> inode >> pathname;
        
        // Parse address range
        size_t dash_pos = addr_range.find('-');
        if (dash_pos != std::string::npos) {
            std::string start_str = addr_range.substr(0, dash_pos);
            std::string end_str = addr_range.substr(dash_pos + 1);
            
            region.start_address = std::stoull(start_str, nullptr, 16);
            region.end_address = std::stoull(end_str, nullptr, 16);
            region.size = region.end_address - region.start_address;
        }
        
        // Parse permissions
        region.is_readable = (perms.find('r') != std::string::npos);
        region.is_writable = (perms.find('w') != std::string::npos);
        region.is_executable = (perms.find('x') != std::string::npos);
        
        // Set protection flags
        region.protection = 0;
        if (region.is_readable) region.protection |= PROT_READ;
        if (region.is_writable) region.protection |= PROT_WRITE;
        if (region.is_executable) region.protection |= PROT_EXEC;
        
        // Set region name
        region.name = pathname.empty() ? "[anonymous]" : pathname;
        
        // Filter regions based on configuration
        bool should_dump = false;
        
        if (UE4_DUMP_FULL_MEMORY) {
            should_dump = true;
        } else {
            if (UE4_DUMP_CODE_SEGMENT && region.is_executable) {
                should_dump = true;
            }
            if (UE4_DUMP_DATA_SEGMENT && region.is_readable && !region.is_executable) {
                should_dump = true;
            }
            if (UE4_DUMP_HEAP_SEGMENT && region.name.find("[heap]") != std::string::npos) {
                should_dump = true;
            }
        }
        
        if (should_dump && region.size > 0) {
            regions.push_back(region);
        }
    }
    
    return regions;
}

bool ue4_dump_region(const UE4MemoryRegion& region, const std::string& output_path) {
    try {
        // Open output file
        std::ofstream out_file(output_path, std::ios::binary | std::ios::app);
        if (!out_file.is_open()) {
            LOGE("Failed to open output file: %s", output_path.c_str());
            return false;
        }
        
        // Read memory region
        std::vector<uint8_t> buffer(region.size);
        size_t bytes_read = 0;
        
        // Read memory in chunks to avoid issues with large regions
        const size_t chunk_size = 1024 * 1024; // 1MB chunks
        size_t offset = 0;
        
        while (offset < region.size) {
            size_t current_chunk = std::min(chunk_size, region.size - offset);
            
            // Use process_vm_readv for safer memory reading
            struct iovec local[1];
            struct iovec remote[1];
            
            local[0].iov_base = buffer.data() + offset;
            local[0].iov_len = current_chunk;
            remote[0].iov_base = (void*)(region.start_address + offset);
            remote[0].iov_len = current_chunk;
            
            ssize_t result = process_vm_readv(getpid(), local, 1, remote, 1, 0);
            
            if (result > 0) {
                bytes_read += result;
                out_file.write(reinterpret_cast<const char*>(buffer.data() + offset), result);
            } else {
                LOGW("Failed to read memory at offset %zu: %s", offset, strerror(errno));
                // Fill with zeros for unreadable regions
                std::vector<uint8_t> zeros(current_chunk, 0);
                out_file.write(reinterpret_cast<const char*>(zeros.data()), current_chunk);
            }
            
            offset += current_chunk;
        }
        
        out_file.close();
        LOGI("Dumped region: %s (0x%lx - 0x%lx, %zu bytes)", 
             region.name.c_str(), region.start_address, region.end_address, bytes_read);
        
        return true;
    } catch (const std::exception& e) {
        LOGE("Exception while dumping region: %s", e.what());
        return false;
    }
}

bool ue4_write_memory_map(const std::vector<UE4MemoryRegion>& regions, const std::string& map_path) {
    try {
        std::ofstream map_file(map_path);
        if (!map_file.is_open()) {
            LOGE("Failed to open memory map file: %s", map_path.c_str());
            return false;
        }
        
        map_file << "UE4 Memory Map\n";
        map_file << "==============\n\n";
        
        size_t total_size = 0;
        
        for (const auto& region : regions) {
            map_file << "Region: " << region.name << "\n";
            map_file << "Address: 0x" << std::hex << region.start_address 
                     << " - 0x" << region.end_address << std::dec << "\n";
            map_file << "Size: " << region.size << " bytes\n";
            map_file << "Protection: ";
            
            if (region.is_readable) map_file << "r";
            if (region.is_writable) map_file << "w";
            if (region.is_executable) map_file << "x";
            if (!region.is_readable && !region.is_writable && !region.is_executable) map_file << "-";
            
            map_file << "\n";
            map_file << "-------------------\n";
            
            total_size += region.size;
        }
        
        map_file << "\nTotal memory dumped: " << total_size << " bytes (" 
                 << (total_size / (1024.0 * 1024.0)) << " MB)\n";
        
        map_file.close();
        LOGI("Memory map written to: %s", map_path.c_str());
        
        return true;
    } catch (const std::exception& e) {
        LOGE("Exception while writing memory map: %s", e.what());
        return false;
    }
}

void ue4_compress_dump(const std::string& input_path, const std::string& output_path) {
    std::ifstream in_file(input_path, std::ios::binary);
    std::ofstream out_file(output_path, std::ios::binary);
    
    if (!in_file.is_open() || !out_file.is_open()) {
        LOGE("Failed to open files for compression");
        return;
    }
    
    // Read input file
    std::vector<uint8_t> input_data((std::istreambuf_iterator<char>(in_file)),
                                   std::istreambuf_iterator<char>());
    in_file.close();
    
    // Compress data
    uLong compressed_size = compressBound(input_data.size());
    std::vector<uint8_t> compressed_data(compressed_size);
    
    if (compress2(compressed_data.data(), &compressed_size,
                  input_data.data(), input_data.size(), Z_BEST_COMPRESSION) == Z_OK) {
        compressed_data.resize(compressed_size);
        
        // Write compressed data
        out_file.write(reinterpret_cast<const char*>(compressed_data.data()), compressed_size);
        out_file.close();
        
        LOGI("Compressed dump: %zu bytes -> %lu bytes (%.1f%% compression)", 
             input_data.size(), compressed_size, 
             (100.0 * compressed_size) / input_data.size());
    } else {
        LOGE("Compression failed");
    }
}

void ue4_dump_memory(const char* game_data_dir) {
    LOGI("Starting UE4 memory dump...");
    
    // Wait a bit for the game to fully load
    std::this_thread::sleep_for(std::chrono::seconds(3));
    
    // Check if this is a UE4 process
    if (!ue4_is_ue4_process()) {
        LOGI("Not a UE4 process, skipping dump");
        return;
    }
    
    // Create output directory
    std::string output_dir = std::string(game_data_dir) + "/files/";
    mkdir(output_dir.c_str(), 0755);
    
    // Generate output paths
    std::string dump_path = output_dir + UE4_DUMP_FILENAME;
    std::string map_path = output_dir + UE4_DUMP_MAP_FILENAME;
    std::string compressed_path = dump_path + ".gz";
    
    // Get memory regions
    LOGI("Scanning memory regions...");
    auto regions = ue4_get_memory_regions();
    
    if (regions.empty()) {
        LOGE("No memory regions found to dump");
        return;
    }
    
    LOGI("Found %zu memory regions to dump", regions.size());
    
    // Write memory map
    ue4_write_memory_map(regions, map_path);
    
    // Remove existing dump file
    unlink(dump_path.c_str());
    
    // Dump each region
    size_t total_dumped = 0;
    for (const auto& region : regions) {
        if (ue4_dump_region(region, dump_path)) {
            total_dumped += region.size;
        }
    }
    
    LOGI("Memory dump completed: %zu bytes dumped to %s", total_dumped, dump_path.c_str());
    
    // Compress if enabled
    if (UE4_DUMP_COMPRESSED) {
        LOGI("Compressing dump file...");
        ue4_compress_dump(dump_path, compressed_path);
        
        // Remove uncompressed file to save space
        unlink(dump_path.c_str());
        LOGI("Compressed dump saved to: %s", compressed_path.c_str());
    }
    
    LOGI("UE4 memory dump completed successfully!");
}