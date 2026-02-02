#!/bin/bash

# Define the location of the source and build directories
TEST_DIR=$(dirname "$0")
PROJECT_ROOT="$TEST_DIR/.."
SRC_DIR="$PROJECT_ROOT/src"

# Attempt to detect where the object files are located.
# Users might build in-tree (src/) or out-of-tree (build/src/).
if [ -f "$PROJECT_ROOT/build/src/galculator-flex_parser.o" ]; then
    BUILD_OBJ_DIR="$PROJECT_ROOT/build/src"
    echo "Detected build directory: $BUILD_OBJ_DIR"
elif [ -f "$SRC_DIR/galculator-flex_parser.o" ]; then
    BUILD_OBJ_DIR="$SRC_DIR"
    echo "Detected build directory: $BUILD_OBJ_DIR"
else
    echo "Error: Could not find compiled object files (e.g., galculator-flex_parser.o)."
    echo "Please compile the project first (./configure && make)."
    exit 1
fi

# Output executable
OUT_EXE="$TEST_DIR/test_parser"

echo "Compiling parser test..."

# Compile the test
# We link against specific object files from the build directory.
# We expect dependencies (GTK3, glib, math, quadmath) to be available on the system.
gcc -DHAVE_CONFIG_H \
    -o "$OUT_EXE" \
    "$TEST_DIR/test_parser.c" \
    "$BUILD_OBJ_DIR/galculator-flex_parser.o" \
    "$BUILD_OBJ_DIR/galculator-calc_basic.o" \
    "$BUILD_OBJ_DIR/galculator-math_functions.o" \
    "$BUILD_OBJ_DIR/galculator-general_functions.o" \
    -I"$SRC_DIR" \
    -I"$PROJECT_ROOT" \
    -I"$PROJECT_ROOT/build" \
    $(pkg-config --cflags --libs gtk+-3.0 glib-2.0) \
    -lm -lquadmath

if [ $? -eq 0 ]; then
    echo "Compilation successful. Running test..."
    echo "----------------------------------------"
    "$OUT_EXE"
    echo "----------------------------------------"
else
    echo "Compilation failed."
    exit 1
fi
