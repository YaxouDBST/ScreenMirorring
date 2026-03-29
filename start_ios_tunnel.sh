#!/usr/bin/env bash
set -euo pipefail

# iOS 17+ developer services need tunneld with root privileges.
# Keep this script running in a dedicated terminal.

echo "[1/2] Restarting usbmuxd..."
sudo systemctl restart usbmuxd

echo "[2/2] Starting pymobiledevice3 tunneld (keep this terminal open)..."
exec sudo env PYTHONPATH="$HOME/.local/lib/python3.13/site-packages" /usr/bin/python3 -m pymobiledevice3 remote tunneld
