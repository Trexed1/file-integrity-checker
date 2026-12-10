#!/bin/sh
# Builds and runs the automated desktop window checks. Needs wxWidgets.
# Run from anywhere: sh tests/run_gui_tests.sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build

c++ -std=c++17 -Wall -Wextra -pedantic -Isrc -Igui \
    tests/gui_test.cpp gui/main_window.cpp gui/drop_zone.cpp \
    src/comparison.cpp src/file_io.cpp src/fingerprint.cpp src/report_format.cpp \
    $(wx-config --cxxflags --libs) $(pkg-config --cflags --libs libcrypto) \
    -o build/gui-test
./build/gui-test
