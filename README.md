# iOS Screen Mirroring App

A web-based screen mirroring application for iOS devices connected via USB. View and control your iPhone/iPad screen directly from a web browser.

**Current Version:** 0.1.0 (Wired USB only)

## Features

- 📱 **Real-time Screen Mirroring** - View iOS device screen in real-time
- 🎮 **Remote Control** - Send touch events, home button, and volume controls
- 🌐 **Web Interface** - Access from any browser via HTTP
- ⚙️ **Adjustable Quality** - Configure JPEG quality and frame rate
- 📊 **Live Statistics** - FPS, latency, and frame count monitoring

## Prerequisites

### Linux System Requirements

- **OS:** Ubuntu 20.04+ or Debian 11+
- **Build Tools:** GCC/Clang, CMake 3.10+
- **Dependencies:**
  - libimobiledevice-1.0-dev
  - libusbmuxd-dev
  - libplist-dev
  - libusb-1.0-0-dev
  - libjpeg-dev (for JPEG encoding)
  - pkg-config

### iOS Device Requirements

- **iOS Version:** iOS 11.0+
- **Connection:** USB cable (Lightning or USB-C)
- **Setup:** Device must be unlocked and must have trusted the computer

## Installation

### 1. Install System Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake pkg-config
sudo apt-get install -y libimobiledevice-1.0-dev libusbmuxd-dev libplist-dev
sudo apt-get install -y libusb-1.0-0-dev libjpeg-dev
```

**macOS:**
```bash
brew install libimobiledevice usbmuxd libusb libjpeg cmake pkg-config
```

### 2. Clone and Build

```bash
cd ~/Documents/ScreenMirorring
mkdir -p build
cd build
cmake ..
make -j$(nproc)
```

### 3. Run the Application

```bash
./mirror_server 8080
```

Then open your browser to: **http://localhost:8080**

## Usage

1. **Connect iOS Device**
   - Plug in your iOS device via USB
   - Unlock the device and tap "Trust" if prompted
   - Wait for the device to appear in the status

2. **Capture Frames**
   - Click "Capture Screenshot" button or press `Space`
   - Single frame will be captured and displayed

3. **Start Live Stream**
   - Click "Start Stream" button or press `Ctrl+S`
   - Streaming will capture frames at the set FPS
   - Click "Stop Stream" to pause

4. **Device Controls**
   - **Home:** Simulate home button press
   - **Lock:** Simulate lock button
   - **Vol +/−:** Control volume

5. **Adjust Settings**
   - **Quality:** Slider from 1-100% (lower = faster, higher = better quality)
   - **Frame Rate:** 15, 20, 30, or 60 FPS

## API Endpoints

### REST API

- `GET /api/device-status` - Get connected device information
- `GET /api/capture` - Capture single screenshot (returns JPEG)
- `POST /api/control` - Send device control commands
- `POST /api/settings` - Update capture settings

### Example API Calls

```bash
# Get device status
curl http://localhost:8080/api/device-status

# Capture screenshot
curl -o screenshot.jpg http://localhost:8080/api/capture

# Send home button
curl -X POST http://localhost:8080/api/control \
  -H "Content-Type: application/json" \
  -d '{"action": "home"}'

# Update quality
curl -X POST http://localhost:8080/api/settings \
  -H "Content-Type: application/json" \
  -d '{"quality": 85}'
```

## Project Structure

```
ScreenMirorring/
├── src/                          # C++ backend source
│   ├── main.cpp                  # Entry point & device initialization
│   ├── ios_device.h/cpp          # iOS device communication
│   ├── screen_capture.h/cpp      # Screen capture & frame processing
│   ├── webserver.h/cpp           # HTTP server implementation
│   └── video_encoder.h/cpp       # Video encoding utilities
├── web/                          # Web frontend
│   ├── index.html                # Main interface
│   ├── style.css                 # UI styling
│   └── script.js                 # Client-side logic
├── build/                        # Build output directory
└── CMakeLists.txt                # Build configuration
```

## Architecture

### Backend (C++)

The C++ backend handles:
- **Device Communication:** libimobiledevice for iOS device interaction
- **USB Multiplexing:** usbmuxd for USB connection management
- **Screen Capture:** Screenshotr service for taking screenshots
- **Web Server:** Custom HTTP server serving the web interface
- **Video Encoding:** JPEG/H.264 encoding support (expandable)

### Frontend (Web)

The web interface provides:
- Real-time screen display
- Remote control buttons
- Settings panel
- Live statistics dashboard
- Keyboard shortcuts for common actions

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `Space` | Capture single frame |
| `Ctrl+S` | Toggle stream on/off |
| `Ctrl+H` | Send home button |

## Troubleshooting

### Device Not Found

```bash
# Check if device is visible
idevice_id -l

# Restart usbmuxd
sudo systemctl restart usbmuxd

# Or manually restart it
sudo killall -9 usbmuxd
usbmuxd
```

### Permission Denied on USB

```bash
# Add current user to plugdev group
sudo usermod -aG plugdev $USER

# Restart udev
sudo udevadm control --reload-rules
sudo udevadm trigger
```

### Screenshotr Service Failed

- Ensure iOS device is unlocked
- Device must trust the computer
- Try unplugging and reconnecting the device
- Restart iOS device if issues persist

### Device Disconnects During Streaming

- Check USB cable connection
- Disable USB Selective Suspend (Windows)
- Try a different USB port
- Update libimobiledevice to latest version

## Performance Tips

1. **Lower Quality** for faster streaming on slow connections
2. **Reduce Frame Rate** if CPU usage is too high
3. **Use WiFi Debugging** (future version) for wireless mirroring
4. **Disable Animations** in iOS settings for better performance

## Roadmap

- [ ] WiFi/Network mirroring support
- [ ] Touch event forwarding (remote control)
- [ ] H.264 video stream support
- [ ] Audio capture
- [ ] Screen recording to file
- [ ] Multiple device support
- [ ] macOS/Windows native apps
- [ ] Mobile app companion
- [ ] Clipboard sharing
- [ ] File transfer

## Known Limitations

- **Wired connection only** (USB currently)
- **Screenshot latency** ~100-300ms depending on device & USB speed
- **No touch input** to iOS device yet (planned)
- **No audio capture** (planned for future)
- **No screen recording** (store captured frames)

## License

MIT License - See LICENSE file for details

## Contributing

Contributions welcome! Please submit pull requests or open issues for bugs/features.

## Resources

- [libimobiledevice](https://github.com/libimobiledevice/libimobiledevice)
- [usbmuxd](https://github.com/libimobiledevice/usbmuxd)
- [iOS Screenshotr Protocol](https://github.com/libimobiledevice/libimobiledevice/wiki)

## Support

For issues, questions, or suggestions:
- Open an issue on GitHub
- Check existing issues for solutions
- Review troubleshooting section above

---

Made with ❤️ for iOS developers and enthusiasts
