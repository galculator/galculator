# Testing galculator

Since the project does not have a built-in unit test suite, ad-hoc regression tests are stored in the `tests/` directory.

## Prerequisites

To run the tests, you need:
1.  **Build Dependencies**: The same dependencies required to build galculator (GTK3 development headers, glib, libquadmath, gcc, make, pkg-config).
2.  **Compiled Project**: The tests link against the object files (`.o`) generated during the build process. You must compile the main project first.

```bash
./configure
make
```

## Running the Parser Test

The `tests/test_parser.c` file verifies the logic of the flex parser, specifically testing that the modulus operator ("mod") is parsed correctly.

We have provided a convenience script to compile and run this test.

### Method 1: Helper Script (Recommended)

From the project root or the `tests/` directory, run:

```bash
./tests/run_tests.sh
```

This script will:
1.  Locate the compiled object files (checking `build/src/` and `src/`).
2.  Compile the `test_parser` executable.
3.  Run the test suite and report results.

### Method 2: Manual Compilation

If you prefer to run the command manually or have a custom build path, you can adapt the following command (assuming you built in `build/`):

```bash
gcc -DHAVE_CONFIG_H -o tests/test_parser tests/test_parser.c \
    build/src/galculator-flex_parser.o \
    build/src/galculator-calc_basic.o \
    build/src/galculator-math_functions.o \
    build/src/galculator-general_functions.o \
    -Isrc -I. -Ibuild \
    $(pkg-config --cflags --libs gtk+-3.0 glib-2.0) \
    -lm -lquadmath

./tests/test_parser
```

## Adding New Tests

To add more parsing tests, modify the `TestCase tests[]` array in `tests/test_parser.c`. Each entry follows this format:

```c
{"expression", expected_result, tolerance, "description"}
```

## What is tested?

- **Regression Test for "mod"**: Verifies that the string "mod" is successfully parsed by the flex parser.
- **Arithmetic Suite**: Basic coverage for addition, multiplication, and operator precedence to ensure no regressions in the core parser.
