# UE4 Memory Dumper - Quick Start Guide

## Prerequisites
- Android device with root access
- Magisk v24+ installed with Zygisk enabled
- Target UE4 game installed

## Quick Setup (5 minutes)

### 1. Configure for your game
Edit `module/src/main/cpp/ue4_game.h` and change the package name:

```cpp
// Change this to your target game package name
#define UE4GamePackageName "com.yourgame.package"
```

**Common UE4 game package names:**
- Fortnite: `com.epicgames.fortnite`
- PUBG Mobile: `com.pubg.imobile` or `com.tencent.ig`
- Call of Duty Mobile: `com.activision.callofduty`
- Genshin Impact: `com.miHoYo.GenshinImpact`

### 2. Build the module
```bash
# Set your Android NDK path
export ANDROID_NDK=/path/to/your/android-ndk

# Run the build script
./build_ue4_dumper.sh
```

### 3. Install and use
1. Copy the generated `ue4dumper.zip` to your device
2. Install it in Magisk Manager
3. Reboot your device
4. Start your UE4 game
5. Check `/data/data/[GamePackageName]/files/` for dump files

## Output Files

After running the game, you'll find:
- `ue4_memory_dump.bin.gz` - Compressed memory dump
- `ue4_memory_map.txt` - Memory region map

## Troubleshooting

### Game not detected
- Check package name in `ue4_game.h`
- Verify game uses UE4 (look for `libUE4.so` in game files)
- Check logcat: `adb logcat | grep UE4`

### No dump files generated
- Ensure Zygisk is enabled in Magisk
- Check if module is properly installed
- Wait for game to fully load before checking

### Build errors
- Make sure ANDROID_NDK is set correctly
- Install required dependencies: `sudo apt install cmake zlib1g-dev`

## Advanced Configuration

### Selective memory dumping
Edit `ue4_game.h` to dump only specific regions:

```cpp
#define UE4_DUMP_FULL_MEMORY     0   // Disable full memory dump
#define UE4_DUMP_CODE_SEGMENT    1   // Dump only code
#define UE4_DUMP_DATA_SEGMENT    1   // Dump only data
#define UE4_DUMP_HEAP_SEGMENT    0   // Skip heap
```

### Disable compression
```cpp
#define UE4_DUMP_COMPRESSED      0   // Save uncompressed dumps
```

## Getting Help

1. Check the full README_UE4.md for detailed documentation
2. Look at `ue4_config_example.h` for all configuration options
3. Check logcat output for error messages
4. Verify your game is actually using UE4

## Legal Notice

This tool is for educational purposes only. Ensure you comply with applicable laws and terms of service.