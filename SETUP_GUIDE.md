# iOS Screen Mirror - Complete Setup Guide

## ✅ Quick Checklist

Your application is **fully built and ready**. Here's what to do:

### Step 1: Physically Connect iOS Device

```
1. Plug iOS device into USB port with lightning/USB-C cable
2. Wait 2-3 seconds for USB connection to establish
```

### Step 2: Trust Your Computer

```
1. Unlock your iOS device
2. You should see a popup: "Trust This Computer?"
3. Tap "Trust"
4. Device will sync and validate the pairing
```

### Step 3: Run Device Setup Script

```bash
# In your project directory:
bash device_setup.sh
```

This will:
- Detect your iOS device
- Verify pairing status
- Fix any connection issues
- Show device info

### Step 4: Start the Mirror Server

```bash
# Run the mirror server (assumes device is set up):
./build/mirror_server 8080

# Expected output:
# === iOS Screen Mirroring Server ===
# [+] Connected to device: 00008122-...
# [+] Lockdownd connection established
# [+] Screenshotr service started
# [+] Screenshotr client created successfully
# [+] Web server started on port 8080
```

### Step 5: Open Web Interface

```
Open in your browser: http://localhost:8080
```

---

## 🆘 Troubleshooting

### "No devices found"

**Problem:** `idevice_id -l` returns nothing

**Solutions:**
1. Check USB cable is properly connected
2. Restart usbmuxd:
   ```bash
   killall -9 usbmuxd 2>/dev/null
   sudo systemctl restart usbmuxd
   sleep 2
   ```
3. Unplug device and replug it
4. Try different USB port
5. If on USB 3.0 hub, try direct computer port

### "Device found but connection fails"

**Problem:** Device detected but screenshotr fails to start

**Solutions:**
1. **Pair the device:**
   ```bash
   idevicepair unpair
   idevicepair pair
   ```
   - Unlock device when prompted
   - Tap "Trust"

2. **Clear pairing records:**
   ```bash
   rm -rf ~/.local/share/usbmuxd/
   idevicepair pair
   ```

3. **Check device trust:**
   ```bash
   ideviceinfo | grep -i "isDeveloperModeEnabled\|ActivationState"
   ```

### "Failed to create lockdownd client"

**Problem:** Lockdownd initialization fails

**What to do:**
1. Device may not trust your computer
2. [Follow the "Trust" steps above](#step-2-trust-your-computer)
3. Run: `bash device_setup.sh`

### "Failed to start screenshotr service"

**Problem:** Screenshotr protocol unavailable

**What to do:**
1. Ensure device is **iOS 11 or later**
2. Device must be **unlocked** and not in recovery mode
3. Try a full device restart
4. Verify pairing: `idevicepair validate`

### USB Connection Keeps Dropping

**Solutions:**
1. Use better USB cable
2. Connect device directly to computer (not hub)
3. In iOS Settings → Privacy → USB Restricted Mode → OFF (if available)

---

## 📋 Complete Command Reference

```bash
# Check device detection
idevice_id -l

# Get device info
ideviceinfo

# Verify pairing
idevicepair validate

# Re-pair device
idevicepair unpair && idevicepair pair

# Restart USB service
sudo systemctl restart usbmuxd

# Check service status
systemctl status usbmuxd

# Run device setup
bash device_setup.sh

# Start mirror server
./build/mirror_server 8080

# Monitor connection
while true; do idevice_id -l; sleep 1; done
```

---

## 🔧 Advanced Configuration

### Custom Port
```bash
./build/mirror_server 9000  # Use port 9000 instead of 8080
```

### Network Access (if added later)
```bash
# Allow remote connections:
# Edit the webserver to listen on 0.0.0.0 instead of 127.0.0.1
```

### Debug Mode
```bash
# Show detailed debugging:
export LIBIMOBILEDEVICE_DEBUG=1
./build/mirror_server 8080
```

---

## 📞 Common Error Codes

| Error | Meaning | Fix |
|-------|---------|-----|
| -1 | Service protocol error | Device not trusted |
| -27 | Device locked/not trusted | Accept "Trust This Computer" |
| -6 | Invalid service descriptor | Restart usbmuxd |
| IDEVICE_E_NO_DEVICE | No device found | Plug in device |
| LOCKDOWN_E_* | Pairing issue | Run `idevicepair pair` |

---

## ✨ Once It Works

When the app successfully connects, you'll see:

```
=== iOS Screen Mirroring Server ===
[+] Connected to device: iPad de yaxou
[+] Lockdownd connection established
[+] Screenshotr service started
[+] Screenshotr client created successfully
[+] Web server started on port 8080
[+] Open http://localhost:8080 in your browser
[+] Press Ctrl+C to stop
```

Then open `http://localhost:8080` in your browser!

---

## 📁 Project Files

- `./build/mirror_server` - The compiled application
- `./device_setup.sh` - Device configuration script
- `./web/` - Web interface (HTML/CSS/JS)
- `./src/` - C++ source code

## 🎯 Next Steps

1. ✅ Build: **DONE** (`./build/mirror_server` ready)
2. ⏳ Connect device and run `bash device_setup.sh`
3. ⏳ Start server: `./build/mirror_server 8080`
4. ⏳ Open browser: `http://localhost:8080`

---

**Status:** Application fully built and ready to use with connected iOS device
