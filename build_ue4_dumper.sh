#!/bin/bash

# UE4 Dumper Build Script
# This script builds the UE4 memory dumper for different architectures

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}=== UE4 Memory Dumper Build Script ===${NC}"

# Check if ANDROID_NDK is set
if [ -z "$ANDROID_NDK" ]; then
    echo -e "${RED}Error: ANDROID_NDK environment variable is not set${NC}"
    echo "Please set it to your Android NDK path:"
    echo "export ANDROID_NDK=/path/to/your/android-ndk"
    exit 1
fi

# Check if NDK exists
if [ ! -d "$ANDROID_NDK" ]; then
    echo -e "${RED}Error: ANDROID_NDK directory does not exist: $ANDROID_NDK${NC}"
    exit 1
fi

echo -e "${GREEN}Using Android NDK: $ANDROID_NDK${NC}"

# Create build directories
BUILD_DIR="build_ue4_dumper"
mkdir -p "$BUILD_DIR"

# Function to build for a specific architecture
build_arch() {
    local arch=$1
    local abi=$2
    local build_dir="$BUILD_DIR/$arch"
    
    echo -e "${YELLOW}Building for $arch ($abi)...${NC}"
    
    mkdir -p "$build_dir"
    cd "$build_dir"
    
    cmake -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" \
          -DANDROID_ABI="$abi" \
          -DANDROID_PLATFORM=android-21 \
          -DMODULE_NAME=ue4dumper \
          -DCMAKE_BUILD_TYPE=Release \
          ../../module/src/main/cpp
    
    make -j$(nproc)
    
    echo -e "${GREEN}Build completed for $arch${NC}"
    cd ../..
}

# Build for all architectures
echo -e "${YELLOW}Starting builds...${NC}"

# ARM64
build_arch "arm64" "arm64-v8a"

# ARM32
build_arch "arm32" "armeabi-v7a"

# x86_64 (for emulator testing)
build_arch "x86_64" "x86_64"

# x86 (for emulator testing)
build_arch "x86" "x86"

echo -e "${GREEN}=== All builds completed successfully! ===${NC}"
echo -e "${YELLOW}Build outputs:${NC}"
echo "  ARM64:   $BUILD_DIR/arm64/libue4dumper.so"
echo "  ARM32:   $BUILD_DIR/arm32/libue4dumper.so"
echo "  x86_64:  $BUILD_DIR/x86_64/libue4dumper.so"
echo "  x86:     $BUILD_DIR/x86/libue4dumper.so"

# Create a simple package structure
echo -e "${YELLOW}Creating package structure...${NC}"
PACKAGE_DIR="$BUILD_DIR/ue4dumper_package"
mkdir -p "$PACKAGE_DIR/META-INF/com/google/android"
mkdir -p "$PACKAGE_DIR/system/lib64"
mkdir -p "$PACKAGE_DIR/system/lib"

# Copy built libraries
cp "$BUILD_DIR/arm64/libue4dumper.so" "$PACKAGE_DIR/system/lib64/"
cp "$BUILD_DIR/arm32/libue4dumper.so" "$PACKAGE_DIR/system/lib/"

# Create update-binary script
cat > "$PACKAGE_DIR/META-INF/com/google/android/update-binary" << 'EOF'
#!/sbin/sh
TMPDIR=/dev/tmp
MOUNTPATH=/dev/magisk_img

# Default permissions
umask 022

# Initial cleanup
rm -rf $TMPDIR 2>/dev/null
mkdir -p $TMPDIR

# echo before loading util_functions
ui_print() { echo "$1"; }

require_new_magisk() {
  ui_print "*******************************"
  ui_print " Please install Magisk v20.0+! "
  ui_print "*******************************"
  exit 1
}

OUTFD=$2
ZIP=$3

mount /data 2>/dev/null

[ -f /data/adb/magisk/util_functions.sh ] || require_new_magisk
. /data/adb/magisk/util_functions.sh
[ $MAGISK_VER_CODE -lt 20000 ] && require_new_magisk

install_module() {
  rm -rf $MODPATH 2>/dev/null
  mkdir -p $MODPATH

  ui_print "- Extracting module files"
  unzip -o "$ZIP" -x 'META-INF/*' -d $MODPATH >&2

  # Default permissions
  set_perm_recursive $MODPATH 0 0 0755 0644
  set_perm_recursive $MODPATH/system 0 0 0755 0644
  set_perm_recursive $MODPATH/system/lib 0 0 0755 0644
  set_perm_recursive $MODPATH/system/lib64 0 0 0755 0644
}

# Check if Magisk is installed
if $BOOTMODE; then
  # Magisk is installed
  MODPATHNAME=zygisk_ue4dumper
  MODULEROOT=$NVBASE/modules
  MODID=zygisk_ue4dumper
  MODPATH=$MODULEROOT/$MODID

  # Create mod paths
  rm -rf $MODPATH
  mkdir -p $MODPATH

  # Extract files
  ui_print "- Extracting module files"
  unzip -o "$ZIP" -x 'META-INF/*' -d $MODPATH >&2

  # Set permissions
  set_perm_recursive $MODPATH 0 0 0755 0644
  set_perm $MODPATH/system/lib/libue4dumper.so 0 0 0644
  set_perm $MODPATH/system/lib64/libue4dumper.so 0 0 0644

  # Create module.prop
  cat > $MODPATH/module.prop << EOF
id=zygisk_ue4dumper
name=Zygisk UE4 Dumper
version=v1.0
versionCode=1
author=UE4 Dumper Team
description=Unreal Engine 4 Memory Dumper with Zygisk
EOF

  # Create post-fs-data.sh
  cat > $MODPATH/post-fs-data.sh << 'EOF'
#!/system/bin/sh
# This script will be executed in post-fs-data mode
# More info in the main Magisk thread

MODDIR=${0%/*}
MODID=${MODDIR##*/}

# Copy the library to zygisk directory
mkdir -p /data/adb/zygisk
cp $MODDIR/system/lib/libue4dumper.so /data/adb/zygisk/ 2>/dev/null
cp $MODDIR/system/lib64/libue4dumper.so /data/adb/zygisk/ 2>/dev/null

# Set permissions
chmod 644 /data/adb/zygisk/libue4dumper.so
EOF

  chmod 755 $MODPATH/post-fs-data.sh

  # Create service.sh
  cat > $MODPATH/service.sh << 'EOF'
#!/system/bin/sh
# This script will be executed in late_start service mode
# More info in the main Magisk thread

MODDIR=${0%/*}
MODID=${MODDIR##*/}

# The module is now loaded
EOF

  chmod 755 $MODPATH/service.sh

  # Create uninstall.sh
  cat > $MODPATH/uninstall.sh << 'EOF'
#!/system/bin/sh
# This script will be executed when the module is uninstalled

# Remove zygisk library
rm -f /data/adb/zygisk/libue4dumper.so

# Clean up any remaining files
rm -rf /data/adb/zygisk/libue4dumper.so
EOF

  chmod 755 $MODPATH/uninstall.sh

  # Skip install if not system install
  if [ -f /data/adb/zygisk/libue4dumper.so ]; then
    ui_print "- Module already installed"
    exit 0
  fi

  # Copy to zygisk
  mkdir -p /data/adb/zygisk
  cp $MODPATH/system/lib/libue4dumper.so /data/adb/zygisk/ 2>/dev/null
  cp $MODPATH/system/lib64/libue4dumper.so /data/adb/zygisk/ 2>/dev/null
  chmod 644 /data/adb/zygisk/libue4dumper.so

  ui_print "- Module installed successfully"
  ui_print "- Please reboot your device"
else
  # Magisk is not installed
  ui_print "*******************************"
  ui_print " Please install Magisk first! "
  ui_print "*******************************"
  exit 1
fi
EOF

chmod 755 "$PACKAGE_DIR/META-INF/com/google/android/update-binary"

# Create updater-script
cat > "$PACKAGE_DIR/META-INF/com/google/android/updater-script" << 'EOF'
#MAGISK
EOF

echo -e "${GREEN}Package created at: $PACKAGE_DIR${NC}"
echo -e "${YELLOW}To create a flashable zip, run:${NC}"
echo "cd $PACKAGE_DIR && zip -r ../ue4dumper.zip ."