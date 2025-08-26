# Zygisk-UE4Dumper
Unreal Engine 4 Memory Dumper with Zygisk, dump UE4 game memory at runtime, can bypass protection, encryption and obfuscation.

## Features
- **UE4 Memory Dumping**: Dumps entire process memory or selective regions
- **Memory Map Generation**: Creates detailed memory map with region information
- **Compression Support**: Compresses dump files to save storage space
- **Selective Dumping**: Can dump only specific memory regions (code, data, heap)
- **Cross-Architecture Support**: Works on ARM and x86 devices
- **Bypass Protection**: Uses Zygisk to bypass anti-cheat and protection mechanisms

## How to use

### 1. Install Magisk and Zygisk
1. Install [Magisk](https://github.com/topjohnwu/Magisk) v24 or later
2. Enable Zygisk in Magisk settings
3. Reboot your device

### 2. Build the module

#### Option A: GitHub Actions (Recommended)
1. Fork this repository
2. Go to the **Actions** tab in your forked repo
3. In the left sidebar, click the **Build** workflow
4. Above the list of workflow runs, select **Run workflow**
5. Input the UE4 game package name and click **Run workflow**
6. Wait for the action to complete and download the artifact

#### Option B: Android Studio
1. Download the source code
2. Edit `module/src/main/cpp/ue4_game.h`, modify `UE4GamePackageName` to your target game package name
3. Use Android Studio to run the gradle task `:module:assembleRelease` to compile
4. The zip package will be generated in the `out` folder

### 3. Install and use
1. Install the generated module in Magisk
2. Reboot your device
3. Start the UE4 game
4. The memory dump will be generated in `/data/data/[GamePackageName]/files/`

## Configuration

Edit `module/src/main/cpp/ue4_game.h` to customize the dumper:

```cpp
// Change this to your target game package name
#define UE4GamePackageName "com.epicgames.ue4game"

// Memory regions to dump
#define UE4_DUMP_CODE_SEGMENT    1   // Dump executable code
#define UE4_DUMP_DATA_SEGMENT    1   // Dump data segments
#define UE4_DUMP_HEAP_SEGMENT    1   // Dump heap memory
#define UE4_DUMP_STACK_SEGMENT   0   // Dump stack (usually not needed)

// Dump options
#define UE4_DUMP_FULL_MEMORY     1   // Dump entire process memory
#define UE4_DUMP_SELECTIVE       0   // Dump only specific regions
#define UE4_DUMP_COMPRESSED      1   // Compress dump files
```

## Output Files

The dumper generates the following files:

- `ue4_memory_dump.bin` - Raw memory dump (or `ue4_memory_dump.bin.gz` if compressed)
- `ue4_memory_map.txt` - Detailed memory map with region information

## Memory Map Format

The memory map contains:
- Memory region addresses and sizes
- Protection flags (read/write/execute)
- Region names and types
- Total memory dumped

## Supported UE4 Libraries

The dumper automatically detects UE4 games by looking for:
- `libUE4.so`
- `libUnrealEngine.so`
- `libEngine.so`
- `libCore.so`
- `libCoreUObject.so`

## Troubleshooting

### Game not detected as UE4
- Check if the game package name is correct in `ue4_game.h`
- Verify that the game uses UE4 libraries
- Check logcat for error messages

### Dump file is empty or corrupted
- Ensure the game has fully loaded before dumping
- Check if the device has enough storage space
- Verify that the process has read permissions

### Module not working
- Make sure Zygisk is enabled in Magisk
- Check if the module is properly installed
- Reboot the device after installation

## Legal Notice

This tool is for educational and research purposes only. Users are responsible for complying with applicable laws and terms of service. The authors are not responsible for any misuse of this software.

## Building from Source

### Prerequisites
- Android NDK
- CMake 3.18.1 or later
- zlib development libraries

### Build Commands
```bash
# Set up environment
export ANDROID_NDK=/path/to/your/ndk
export ANDROID_SDK=/path/to/your/sdk

# Build for ARM64
mkdir build-arm64 && cd build-arm64
cmake -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a \
      -DANDROID_PLATFORM=android-21 \
      -DMODULE_NAME=ue4dumper \
      ../module/src/main/cpp
make

# Build for ARM32
mkdir build-arm32 && cd build-arm32
cmake -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=armeabi-v7a \
      -DANDROID_PLATFORM=android-21 \
      -DMODULE_NAME=ue4dumper \
      ../module/src/main/cpp
make
```

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

## License

This project is licensed under the MIT License - see the LICENSE file for details.