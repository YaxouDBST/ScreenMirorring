#!/usr/bin/env bash
set -euo pipefail

# Touch/control helper using WebDriverAgent via pymobiledevice3.
# Requires:
# 1) Device connected and trusted
# 2) Developer Disk Image mounted
# 3) tunneld running (start_ios_tunnel.sh)

PMD3="$HOME/.local/bin/pymobiledevice3"
if [ ! -x "$PMD3" ]; then
  echo "pymobiledevice3 not found at $PMD3"
  exit 1
fi

if [ "$#" -lt 1 ]; then
  cat <<'USAGE'
Usage:
  bash ios_touch.sh status
  bash ios_touch.sh unlock
  bash ios_touch.sh press home
  bash ios_touch.sh press lock
  bash ios_touch.sh swipe 200 900 200 300
  bash ios_touch.sh tap "Settings" [accessibility id|name|label|xpath] [bundle_id]
  bash ios_touch.sh screenshot /tmp/ios.png

Examples:
  bash ios_touch.sh status
  bash ios_touch.sh press home
  bash ios_touch.sh swipe 300 1000 300 300
  bash ios_touch.sh tap "General" name com.apple.Preferences
USAGE
  exit 1
fi

cmd="$1"
shift || true

case "$cmd" in
  status)
    exec "$PMD3" developer wda status --tunnel
    ;;
  unlock)
    exec "$PMD3" developer wda unlock --tunnel
    ;;
  press)
    if [ "$#" -lt 1 ]; then
      echo "Missing button name (home|lock|volumeup|volumedown)"
      exit 1
    fi
    exec "$PMD3" developer wda press --tunnel "$@"
    ;;
  swipe)
    if [ "$#" -ne 4 ]; then
      echo "Usage: bash ios_touch.sh swipe START_X START_Y END_X END_Y"
      exit 1
    fi
    exec "$PMD3" developer wda swipe --tunnel "$1" "$2" "$3" "$4"
    ;;
  tap)
    if [ "$#" -lt 1 ]; then
      echo "Usage: bash ios_touch.sh tap \"SELECTOR\" [USING] [BUNDLE_ID]"
      exit 1
    fi
    selector="$1"
    using="${2:-accessibility id}"
    bundle_id="${3:-com.apple.Preferences}"
    exec "$PMD3" developer wda tap --tunnel --using "$using" --bundle-id "$bundle_id" "$selector"
    ;;
  screenshot)
    out="${1:-/tmp/ios_wda.png}"
    exec "$PMD3" developer wda screenshot --tunnel "$out"
    ;;
  *)
    echo "Unknown command: $cmd"
    exit 1
    ;;
esac
