#!/bin/bash

# iOS Screen Mirroring App - Setup Script
# This script installs dependencies and builds the project

set -e

echo "=========================================="
echo "iOS Screen Mirroring App - Setup Script"
echo "=========================================="
echo ""

# Detect OS
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    # Detect Linux distribution
    if [ -f /etc/os-release ]; then
        . /etc/os-release
        DISTRO=$ID
    fi
    
    echo "[*] Detected Linux distribution: $DISTRO"
    
    if [ "$DISTRO" == "ubuntu" ] || [ "$DISTRO" == "debian" ]; then
        echo "[*] Installing dependencies for Ubuntu/Debian..."
        sudo apt-get update
        sudo apt-get install -y build-essential cmake pkg-config
        sudo apt-get install -y libimobiledevice-1.0-dev libusbmuxd-dev libplist-dev
        sudo apt-get install -y libusb-1.0-0-dev libjpeg-dev libssl-dev
    elif [ "$DISTRO" == "fedora" ] || [ "$DISTRO" == "rhel" ] || [ "$DISTRO" == "centos" ]; then
        echo "[*] Installing dependencies for Fedora/RHEL..."
        sudo dnf install -y cmake gcc-c++ make
        sudo dnf install -y libimobiledevice-devel usbmuxd-devel libplist-devel
        sudo dnf install -y libusbx-devel libjpeg-turbo-devel openssl-devel
    else
        echo "[!] Unsupported Linux distribution: $DISTRO"
        echo "[*] You may need to install dependencies manually"
    fi
    
elif [[ "$OSTYPE" == "darwin"* ]]; then
    echo "[*] Detected macOS"
    
    # Check if Homebrew is installed
    if ! command -v brew &> /dev/null; then
        echo "[!] Homebrew not found. Please install from https://brew.sh"
        exit 1
    fi
    
    echo "[*] Installing dependencies via Homebrew..."
    brew install cmake pkg-config libimobiledevice usbmuxd libusb jpeg openssl
    
else
    echo "[!] Unsupported OS: $OSTYPE"
    exit 1
fi

echo ""
echo "[*] Verifying dependencies..."

# Check required commands
for cmd in cmake pkg-config; do
    if ! command -v $cmd &> /dev/null; then
        echo "[!] Required command not found: $cmd"
        exit 1
    fi
done

echo "[+] All required tools found"
echo ""

# Create build directory
echo "[*] Creating build directory..."
mkdir -p build
cd build

# Configure build
echo "[*] Configuring CMake..."
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
echo "[*] Building project..."
make -j$(nproc || sysctl -n hw.ncpu)

echo ""
echo "=========================================="
echo "[+] Build completed successfully!"
echo "=========================================="
echo ""
echo "Next steps:"
echo "1. Connect your iOS device via USB"
echo "2. Unlock the device and tap 'Trust'"
echo "3. Run: ./mirror_server"
echo "4. Open http://localhost:8080 in your browser"
echo ""
