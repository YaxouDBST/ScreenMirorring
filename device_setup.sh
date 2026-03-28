#!/bin/bash

# iOS Screen Mirror - Device Setup Script
# This script helps configure your iOS device for screen mirroring

echo "=========================================="
echo "iOS Screen Mirror - Device Setup"
echo "=========================================="
echo ""

# Check if device is connected
echo "[*] Checking for connected devices..."
DEVICES=$(idevice_id -l)

if [ -z "$DEVICES" ]; then
    echo "[!] No devices found"
    echo "[!] Connect your iOS device via USB and try again"
    exit 1
fi

echo "[+] Found device(s): $DEVICES"
echo ""

# Use first device
UDID=$(echo "$DEVICES" | head -1)
echo "[*] Using device: $UDID"
echo ""

# Restart usbmuxd to clear stale connections
echo "[*] Restarting USB daemon..."
sudo systemctl restart usbmuxd 2>/dev/null || sudo killall -9 usbmuxd 2>/dev/null
sleep 2

# Get device info
echo "[*] Getting device information..."
ideviceinfo -u "$UDID" 2>/dev/null | grep -E "DeviceName|ProductVersion|ActivationState" || true
echo ""

# Check pairing status
echo "[*] Checking pairing status..."
if idevicepair -u "$UDID" validate 2>&1 | grep -q "SUCCESS"; then
    echo "[+] Device is properly paired"
else
    echo "[!] Device is not paired. Attempting to pair now..."
    echo "[!] Please unlock your device and tap 'Trust' on the 'Trust Computer?' prompt"
    echo ""
    sleep 5
    
    if idevicepair -u "$UDID" pair; then
        echo "[+] Pairing successful!"
    else
        echo "[!] Pairing failed. Please try:"
        echo "    1. Unplug the USB cable"
        echo "    2. Unlock your device"
        echo "    3. Plug back in"
        echo "    4. Look for 'Trust This Computer?' and tap 'Trust'"
        echo "    5. Run this script again"
        exit 1
    fi
fi

echo ""
echo "=========================================="
echo "[+] Device setup complete!"
echo "=========================================="
echo ""
echo "You can now run:"
echo "  ./build/mirror_server 8080"
echo ""
