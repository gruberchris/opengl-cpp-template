#!/bin/bash
# Build dependencies installation script for Ubuntu/Debian

echo "Installing OpenGL development dependencies..."

# Keep this list in sync with .github/workflows/build.yml
packages=(
    "xorg-dev"
    "libwayland-dev"
    "libxkbcommon-dev"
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
