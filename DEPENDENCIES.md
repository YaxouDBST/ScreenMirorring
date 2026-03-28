# iOS Screen Mirroring App - Dependencies

## System Dependencies

### Ubuntu/Debian
```bash
sudo apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    libimobiledevice-1.0-dev \
    libusbmuxd-dev \
    libplist-dev \
    libusb-1.0-0-dev \
    libjpeg-dev \
    libssl-dev
```

### macOS
```bash
brew install \
    cmake \
    pkg-config \
    libimobiledevice \
    usbmuxd \
    libusb \
    jpeg
```

### Fedora/RHEL
```bash
sudo dnf install -y \
    cmake \
    gcc-c++ \
    make \
    libimobiledevice-devel \
    usbmuxd-devel \
    libplist-devel \
    libusbx-devel \
    libjpeg-turbo-devel
```

## C++ Libraries Used

| Library | Version | Purpose |
|---------|---------|---------|
| libimobiledevice | 1.0+ | iOS device communication |
| usbmuxd | 1.1.0+ | USB multiplexing |
| libplist | 2.2+ | Plist parsing for iOS protocols |
| libusb | 1.0+ | USB device access |
| libjpeg | 9c+ | JPEG image encoding |

## Optional Build Dependencies

- **libopenssl-dev**: For secure connections (future)
- **libavcodec-dev**: For H.264 encoding (future)
- **libavformat-dev**: For video container support (future)

## Development Tools

- CMake 3.10 or later
- GCC 7+ or Clang 5+
- make or ninja
- git

## Installation Notes

1. **Ubuntu 20.04 LTS** - All packages available in default repos
2. **Ubuntu 18.04** - May need PPA for newer libimobiledevice
3. **Debian 11** - All packages available
4. **macOS** - Homebrew recommended
5. **CentOS/RHEL** - Use EPEL repo for some packages if needed

## Verify Installation

```bash
# Check libimobiledevice
pkg-config --modversion libimobiledevice-1.0

# Check usbmuxd
pkg-config --modversion usbmuxd

# Check libjpeg
pkg-config --modversion libjpeg
```

## Building with Different Options

```bash
# Standard build
cd build
cmake ..
make

# Debug build with symbols
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build with optimizations
cmake -DCMAKE_BUILD_TYPE=Release ..

# With custom library paths
cmake -DCMAKE_PREFIX_PATH=/usr/local ..
```

## Troubleshooting Missing Dependencies

### Cannot find libimobiledevice
```bash
# Usually available in system repos, if not compile from source:
git clone https://github.com/libimobiledevice/libimobiledevice.git
cd libimobiledevice
./autogen.sh
./configure
make && sudo make install
```

### Cannot find usbmuxd
```bash
# Similar process:
git clone https://github.com/libimobiledevice/usbmuxd.git
cd usbmuxd
./autogen.sh
./configure
make && sudo make install
```

### pkg-config not finding libraries
```bash
# Update PKG_CONFIG_PATH
export PKG_CONFIG_PATH="/usr/local/lib/pkgconfig:$PKG_CONFIG_PATH"
```
