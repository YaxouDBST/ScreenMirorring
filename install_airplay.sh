#!/usr/bin/env bash
set -euo pipefail

echo "[1/4] Installation des dependances systeme..."
sudo apt-get update
sudo apt-get install -y \
  git \
  cmake \
  build-essential \
  pkg-config \
  libssl-dev \
  libavahi-compat-libdnssd-dev \
  libplist-dev \
  libmbedtls-dev \
  libx264-dev \
  libx11-dev \
  libgl1-mesa-dev \
  libgles2-mesa-dev \
  libasound2-dev \
  libpulse-dev \
  libgstreamer1.0-dev \
  libgstreamer-plugins-base1.0-dev \
  gstreamer1.0-tools \
  gstreamer1.0-plugins-base \
  gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad

echo "[2/4] Recuperation de UxPlay..."
if [ ! -d uxplay ]; then
  git clone https://github.com/FDH2/UxPlay.git uxplay
else
  echo "uxplay/ existe deja, mise a jour..."
  git -C uxplay pull --ff-only
fi

echo "[3/4] Compilation..."
cmake -S uxplay -B uxplay/build -DCMAKE_BUILD_TYPE=Release
cmake --build uxplay/build -j"$(nproc)"

echo "[4/4] Installation locale..."
mkdir -p "$HOME/.local/bin"
cp uxplay/build/uxplay "$HOME/.local/bin/uxplay"
chmod +x "$HOME/.local/bin/uxplay"

echo
echo "OK: UxPlay installe dans $HOME/.local/bin/uxplay"
echo "Lance: ./run_airplay.sh"
