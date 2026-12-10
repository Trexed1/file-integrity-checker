#!/bin/sh
# Builds the terminal program and the desktop window into build/.
# Run from anywhere: sh build.sh
set -eu
cd "$(dirname "$0")"
mkdir -p build

core="src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp"
flags="-std=c++17 -Wall -Wextra -pedantic"

echo "Building build/file-integrity-checker"
c++ $flags src/main.cpp $core \
    $(pkg-config --cflags --libs libcrypto) -o build/file-integrity-checker

if command -v wx-config > /dev/null; then
    echo "Building build/file-integrity-gui"
    c++ $flags -Isrc gui/gui_app.cpp gui/main_window.cpp gui/drop_zone.cpp $core \
        $(wx-config --cxxflags --libs) $(pkg-config --cflags --libs libcrypto) \
        -o build/file-integrity-gui
else
    echo "Skipping the desktop window: wxWidgets is not installed (see README)."
fi
echo "Done"
