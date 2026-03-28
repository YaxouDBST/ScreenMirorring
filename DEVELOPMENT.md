# Development Guide - iOS Screen Mirror

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    Web Browser                              │
│  (HTML/CSS/JS Interface)                                    │
└────────────────────┬────────────────────────────────────────┘
                     │ HTTP (localhost:8080)
                     ↓
┌─────────────────────────────────────────────────────────────┐
│              C++ HTTP Server (WebServer)                     │
│  ├─ Handle HTTP requests                                    │
│  ├─ Serve web interface                                     │
│  └─ Route API calls                                         │
└────────┬────────────────────────────────────────────────────┘
         │
    ┌────┴─────────────────────────┐
    ↓                              ↓
┌──────────────────────┐   ┌──────────────────────┐
│ ScreenCapture        │   │ IOSDevice            │
│ ├─ Frame encoding    │   │ ├─ Device lifecycle  │
│ ├─ JPEG compression  │   │ ├─ Screenshot API    │
│ └─ Stats tracking    │   │ └─ Control commands  │
└──────────┬───────────┘   └──────────┬───────────┘
           │                          │
           └──────────┬───────────────┘
                      ↓
         ┌────────────────────────┐
         │  libimobiledevice      │
         │  + usbmuxd + usblib    │
         └────────────┬───────────┘
                      ↓
         ┌────────────────────────┐
         │   iOS Device (USB)     │
         │   Screenshotr Service  │
         └────────────────────────┘
```

## Component Responsibilities

### Main (src/main.cpp)
- Entry point and CLI argument parsing
- Signal handling (Ctrl+C)
- Component initialization sequence
- Lifecycle management

### IOSDevice (src/ios_device.h/cpp)
**Responsibilities:**
- Manage device connection/disconnection
- Query device info (name, UDID, OS version)
- Interface with screenshotr service
- Handle device lifecycle events

**Key Methods:**
- `connect()` - Connect to iOS device via USB
- `disconnect()` - Clean shutdown
- `captureScreenshot()` - Get raw image data
- `sendTouchEvent()` - Send touch input (TODO)

**Uses:**
- `libimobiledevice` for device communication
- `usbmuxd` for USB multiplexing
- `plist` for protocol parsing

### ScreenCapture (src/screen_capture.h/cpp)
**Responsibilities:**
- Frame capture loop management
- Image encoding (JPEG)
- Quality and FPS settings
- Statistics tracking

**Key Methods:**
- `captureFrame()` - Get single encoded frame
- `startContinuousCapture()` - Begin streaming
- `setQuality()` - Configure compression
- `setFrameRate()` - Set target FPS

**Uses:**
- `IOSDevice` for raw frames
- `VideoEncoder` for compression

### WebServer (src/webserver.h/cpp)
**Responsibilities:**
- HTTP server implementation
- Request routing
- Static file serving (HTML/CSS/JS)
- API endpoint handling

**Current Endpoints:**
- `GET /` - Serve index.html
- `GET /api/device-status` - JSON device info
- `GET /api/capture` - JPEG screenshot
- `POST /api/control` - Device commands
- `POST /api/settings` - Update settings

### VideoEncoder (src/video_encoder.h/cpp)
**Responsibilities:**
- Image compression/encoding
- Codec implementations
- Future: H.264 support

**Methods:**
- `encodeJPEG()` - JPEG compression
- `encodeH264()` - H.264 encoding (TODO)

## Development Workflow

### Adding a New Feature

1. **Identify the component** affected
2. **Add header declarations** to .h file
3. **Implement methods** in .cpp file
4. **Update CMakeLists.txt** if adding libraries
5. **Test** with sample code
6. **Update documentation**

### Example: Adding Volume Control

```cpp
// In ios_device.h - add method declaration
bool sendVolumeUp();
bool sendVolumeDown();

// In ios_device.cpp - implement
bool IOSDevice::sendVolumeUp() {
    // TODO: Use misagent or similar service
    return false;
}

// In webserver.cpp - add API endpoint
if (path == "/api/control") {
    std::string action = parseJSON(request)["action"];
    if (action == "volume_up") {
        ios_device->sendVolumeUp();
    }
}

// In web/script.js - add UI button handler
function sendVolumeUp() {
    fetch('/api/control', {
        method: 'POST',
        body: JSON.stringify({ action: 'volume_up' })
    });
}
```

## Building & Testing

### Full Build
```bash
cd /path/to/ScreenMirorring
rm -rf build
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make -j$(nproc)
```

### Individual Component Testing

```cpp
// Test IOSDevice directly
IOSDevice device;
if (device.connect()) {
    std::cout << "Device: " << device.getDeviceName() << std::endl;
    
    std::vector<uint8_t> screenshot;
    if (device.captureScreenshot(screenshot)) {
        std::cout << "Captured: " << screenshot.size() << " bytes" << std::endl;
    }
    device.disconnect();
}
```

### Debug Execution
```bash
cd build
gdb ./mirror_server
(gdb) run 8080
# ... interact with app ...
(gdb) bt  # Print backtrace on crash
(gdb) quit
```

## Library Integration

### Adding libjpeg

1. **Header:**
```cpp
#include <jpeglib.h>
```

2. **CMakeLists.txt:**
```cmake
find_package(JPEG REQUIRED)
target_link_libraries(mirror_server ${JPEG_LIBRARIES})
```

3. **Implementation** in video_encoder.cpp

### Adding FFmpeg (Future)

```cmake
find_package(FFmpeg REQUIRED)
# Then link libavcodec, libavformat, etc.
```

## Debugging Tips

### Check Device Connection
```bash
# List connected devices
idevice_id -l

# Get detailed device info
ideviceinfo
```

### Enable Verbose Logging
```bash
# Build with debug symbols
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Increase log level
LIBIMOBILEDEVICE_DEBUG=1 ./mirror_server
```

### Monitor USB Communication
```bash
# Watch USB traffic
sudo wireshark  # Filter for USB

# Or use libusb debug
export LIBUSB_DEBUG=4
```

### Profile Performance
```bash
# Check memory usage
valgrind ./mirror_server

# Check CPU usage
perf record -g ./mirror_server
perf report
```

## Code Style

- Use `camelCase` for methods and variables
- Use `PascalCase` for class names
- Use `UPPER_SNAKE` for constants
- Keep functions under 100 lines
- Add comments for complex logic

## Testing Checklist

- [ ] Compiles without warnings
- [ ] Connects to iOS device
- [ ] Captures screenshot successfully
- [ ] Web interface loads
- [ ] Buttons respond to clicks
- [ ] Statistics update correctly
- [ ] No memory leaks (valgrind)
- [ ] Handles device disconnect gracefully
- [ ] Clean shutdown on Ctrl+C

## Common Pitfalls

1. **Forgetting to `free()` allocated memory** - Use unique_ptr
2. **Blocking main thread** - Use threads for long operations
3. **Not checking error codes** - Verify all API calls
4. **Hardcoded paths** - Use CMake variables
5. **Missing error handling** - Log all errors

## Performance Optimization

### Frontend
- Reduce image size client-side
- Use RequestAnimationFrame for smooth updates
- Cache static assets

### Backend
- Lower JPEG quality at higher FPS
- Frame dropping when behind
- Connection pooling for HTTP

## Future Enhancements

### Phase 2 (Touch Input)
- Implement misagent service integration
- Send touch coordinates to device
- Handle multi-touch gestures

### Phase 3 (H.264 Streaming)
- Integrate libx264
- Implement streaming protocol
- Reduce bandwidth usage

### Phase 4 (Audio)
- Capture audio from device
- Stream via WebRTC
- Sync with video

### Phase 5 (WiFi)
- Use Avahi/mDNS discovery
- TCP/IP connections instead of USB
- Over-the-air sync

## Resources

- [libimobiledevice API Docs](https://github.com/libimobiledevice/libimobiledevice/wiki)
- [Screenshotr Protocol](https://www.libimobiledevice.org/)
- [iOS Transport Layer](https://github.com/libimobiledevice/usbmuxd)
- [C++ Modern Best Practices](https://isocpp.github.io/CppCoreGuidelines/)

---

**Last Updated:** March 2026 | **Version:** 0.1.0
