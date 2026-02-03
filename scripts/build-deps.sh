#!/bin/bash
# Build dependencies installation script for Ubuntu/Debian

echo "Installing OpenGL development dependencies..."

packages=(
    "libxrandr-dev"
    "libxinerama-dev"
    "libxcursor-dev"
    "libxi-dev"
    "libxext-dev"
    "libgl1-mesa-dev"
)

for pkg in "${packages[@]}"; do
    if ! dpkg -l | grep -q "^ii.*$pkg"; then
        echo "Package $pkg needs to be installed"
        echo "Run: sudo apt-get install ${packages[*]}"
        exit 1
    fi
done

echo "All dependencies installed!"
