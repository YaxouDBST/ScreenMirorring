#!/usr/bin/env bash
set -euo pipefail

RECEIVER_NAME="${1:-Apple TV Yaxou}"
FPS="${FPS:-60}"

if [ ! -x "$HOME/.local/bin/uxplay" ] && ! command -v uxplay >/dev/null 2>&1; then
  echo "uxplay introuvable. Lance d'abord: ./install_airplay.sh"
  exit 1
fi

UXPLAY_BIN="${HOME}/.local/bin/uxplay"
if ! [ -x "$UXPLAY_BIN" ]; then
  UXPLAY_BIN="$(command -v uxplay)"
fi

echo "Demarrage du recepteur AirPlay: $RECEIVER_NAME"
echo "Sur iPhone: Centre de controle > Recopie de l'ecran > $RECEIVER_NAME"

airplay_cmd=(
  "$UXPLAY_BIN"
  -n "$RECEIVER_NAME"
  -fps "$FPS"
)

"${airplay_cmd[@]}"
