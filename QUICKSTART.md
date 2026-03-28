# Quick Start Guide - iOS Screen Mirror

## ⚡ 30-Second Quick Start

### 1️⃣ Install Dependencies
```bash
cd ~/Documents/ScreenMirorring
bash setup.sh
```

### 2️⃣ Connect iOS Device
- Plug in your iPhone/iPad via USB
- Unlock device and tap **"Trust"** when prompted
- Verify connection: `idevice_id -l` (should show your device UDID)

### 3️⃣ Run the Server
```bash
cd build
./mirror_server 8080
```

You should see:
```
=== iOS Screen Mirroring Server ===
[+] Connected to device: iPhone
[+] Device UDID: xxxxx...
[+] Web server started on port 8080
[+] Open http://localhost:8080 in your browser
```

### 4️⃣ Open Web Interface
Open your browser to: **http://localhost:8080**

## 📱 Basic Usage

| Action | Method |
|--------|--------|
| Capture Screenshot | Click "📸 Capture Screenshot" or press `Space` |
| Start Live Stream | Click "▶️ Start Stream" or press `Ctrl+S` |
| Home Button | Click "🏠 Home" or press `Ctrl+H` |
| Adjust Quality | Use slider (lower = faster) |
| Change FPS | Select from dropdown (15/20/30/60) |

## 🆘 Common Issues

### "Device Not Found"
```bash
# Check if device is visible
idevice_id -l

# If empty, restart USB daemon
sudo killall -9 usbmuxd
usbmuxd

# Try unplugging and reconnecting
```

### "Permission Denied"
```bash
# Add yourself to plugdev group
sudo usermod -aG plugdev $USER

# Log out and back in, or:
newgrp plugdev
```

### "Screenshotr Service Failed"
- Unlock your iOS device
- Ensure it trusts your computer
- Try restarting the device

## 📋 Project Structure

```
ScreenMirorring/
├── src/              ← C++ backend source (iOS communication)
├── web/              ← Web interface (HTML/CSS/JS)
├── build/            ← Compiled binaries (after make)
├── README.md         ← Full documentation
├── CMakeLists.txt    ← Build configuration
└── setup.sh          ← Auto-setup script
```

## 🔧 Build Options

```bash
cd build

# Standard build
cmake ..
make

# Debug build (with debug symbols)
cmake -DCMAKE_BUILD_TYPE=Debug ..
make

# Release build (optimized)
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

## 🌐 Web Interface Endpoints

- `http://localhost:8080/` - Main interface
- `GET /api/device-status` - Device information (JSON)
- `GET /api/capture` - Screenshot (JPEG image)
- `POST /api/control` - Send commands
- `POST /api/settings` - Update settings

## ⌨️ Keyboard Shortcuts

| Key | Action |
|-----|--------|
| `Space` | Capture frame |
| `Ctrl+S` | Toggle stream |
| `Ctrl+H` | Send home button |

## 📊 Performance Tips

1. **Lower Quality** (40-60%) → Faster streaming
2. **Reduce FPS** to 15-20 → Lower CPU usage
3. **Use USB 3.0** port → Better speed
4. **Close other apps** → More resources
5. **WiFi optional** (planned for v1.0)

## 🐛 Debug Mode

To see more detailed logging:
```bash
# Compile with debug info
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make

# Run with verbose output
./mirror_server 8080 --verbose
```

## 📞 Need Help?

1. Check [README.md](README.md) for full documentation
2. Review [DEPENDENCIES.md](DEPENDENCIES.md) for system setup
3. Check troubleshooting section in README.md
4. Review error messages in terminal output

## 🎯 Next Steps After Setup

1. ✅ Verify web interface loads
2. ✅ Test single screenshot capture
3. ✅ Try 30 FPS streaming (30 frames)
4. ✅ Adjust quality/FPS for your machine
5. ✅ Try device controls (home button)

## ⚠️ Known Limitations (v0.1.0)

- ❌ Touch input not supported yet
- ❌ Audio not captured
- ❌ WiFi not available (USB only)
- ❌ No screen recording
- ❌ Single device only

→ See README.md for full roadmap

---

**Version:** 0.1.0 | **Status:** Wired USB Mirroring Only
