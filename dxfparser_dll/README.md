# DXF Parser DLL - Reusable Code Extracted from libdxfrw

## Overview
This directory contains a DLL wrapper that extracts only the DXF parsing functionality from the libdxfrw repository. It provides a simplified API for reading DXF files and extracting Line, Arc, and Circle entities organized by layer.

## Files Created

### Header Files
1. **dxfparser.h** - Public API header (matches your specification)
   - Defines `IDxfObject` base class
   - Defines `CDxfLine`, `CDxfArc`, `CDxfCircle` entity classes
   - Defines `wfileDxf` main interface class
   - Uses wide strings (`wstring`) for file paths and layer names

2. **CDXFParser.h** - Internal parser implementation header
   - Implements `DRW_Interface` callback pattern from libdxfrw
   - Handles entity extraction and storage by layer

### Implementation Files
3. **CDXFParser.cpp** - Parser implementation
   - Converts between wide strings and UTF-8 for libdxfrw compatibility
   - Implements all required `DRW_Interface` callbacks
   - Extracts Line, Arc, and Circle entities with their properties

4. **wfileDxf.cpp** - Public API implementation
   - Wraps the internal parser
   - Provides the methods specified in your header

### Build Configuration
5. **CMakeLists.txt** - CMake build configuration
   - Builds shared library (`.so` on Linux, `.dll` on Windows)
   - Includes only necessary libdxfrw source files
   - Links against iconv for character encoding

## Reused libdxfrw Components

The following source files from `/workspace/src/` are included:

### Core Library
- `libdxfrw.cpp` - Main DXF read/write engine
- `drw_entities.cpp` - Entity data structures
- `drw_objects.cpp` - Object data structures (layers, etc.)
- `drw_header.cpp` - Header information
- `drw_classes.cpp` - Class definitions

### Internal Components
- `intern/dxfreader.cpp` - DXF file reader (ASCII & binary)
- `intern/dxfwriter.cpp` - DXF file writer (for future write support)
- `intern/drw_textcodec.cpp` - Character encoding conversion
- `intern/dwgutil.cpp` - Utility functions
- `intern/dwgbuffer.cpp` - Buffer handling
- `intern/rscodec.cpp` - Error correction codec

## Building

### On Linux
```bash
cd /workspace/dxfparser_dll
mkdir -p build && cd build
cmake ..
make
```

Output: `libdxfparser.so` (2.2 MB)

### On Windows (with Visual Studio)
```bash
cd /workspace/dxfparser_dll
mkdir -p build && cd build
cmake -G "Visual Studio 17 2022" ..
cmake --build . --config Release
```

Output: `dxfparser.dll`

## Testing

The project includes a comprehensive test suite using Google Test (gtest) that validates the DXF parsing functionality. The tests cover both the internal `CDXFParser` class and the public `wfileDxf` API.

### Prerequisites

- CMake 3.10 or higher
- A C++ compiler with C++11 support or later
- Internet connection (for downloading Google Test during first build)

### Building and Running Tests

#### On Linux

```bash
# Navigate to the project directory
cd /workspace/dxfparser_dll

# Create build directory and configure with tests enabled
mkdir -p build && cd build
cmake .. -DBUILD_TESTS=ON

# Build the library and tests
make

# Run all tests
ctest

# Or run the test executable directly for verbose output
./tests/dxfparser_tests

# Run specific test cases (using Google Test filters)
./tests/dxfparser_tests --gtest_filter="CDXFParserTest.ExtractLineEntities"
./tests/dxfparser_tests --gtest_filter="WfileDxfTest.*"
./tests/dxfparser_tests --gtest_filter="*Arc*"

# Run tests with detailed output
./tests/dxfparser_tests --gtest_output=xml:test_results.xml
```

#### On Windows (with Visual Studio)

```powershell
# Navigate to the project directory
cd /workspace/dxfparser_dll

# Create build directory and configure
mkdir -p build && cd build
cmake -G "Visual Studio 17 2022" .. -DBUILD_TESTS=ON

# Build in Release configuration
cmake --build . --config Release

# Run tests using ctest
ctest -C Release

# Or run the test executable directly
.\tests\Release\dxfparser_tests.exe

# Run specific test cases
.\tests\Release\dxfparser_tests.exe --gtest_filter="CDXFParserTest.*"
```

### Test Structure

The test suite consists of two main test files:

1. **test_dxfparser.cpp** - Tests for the internal `CDXFParser` class (13 tests):
   - File parsing (valid, invalid, non-existent files)
   - Entity extraction (Line, Arc, Circle)
   - Layer classification
   - Coordinate and property validation
   - Parser reusability
   - Entity type enum validation

2. **test_wfiledxf.cpp** - Tests for the public `wfileDxf` API (15 tests):
   - Constructor behavior (valid/invalid files)
   - Layer operations (`classify_layer`, `get_layer`)
   - Entity structure validation (Line, Circle, Arc)
   - Color property validation
   - Smart pointer management
   - POS 3D coordinate structure
   - Entity type consistency

### Test Fixtures

Test fixtures (sample DXF files) are located in `tests/fixtures/`:

- **simple.dxf** - A minimal DXF file with basic entities (lines, circles, arcs) on multiple layers
- **complete.dxf** - A more comprehensive DXF file with headers, tables, and multiple entity types

These fixtures are automatically copied to the build directory during the CMake configuration step.

### Example Test Output

When running tests successfully, you should see output similar to:

```
[==========] Running 28 tests from 2 test suites.
[----------] Global test environment set-up.
[----------] 13 tests from CDXFParserTest
[ RUN      ] CDXFParserTest.ParseNonExistentFile
[       OK ] CDXFParserTest.ParseNonExistentFile (0 ms)
[ RUN      ] CDXFParserTest.ParseSimpleDXFFile
[       OK ] CDXFParserTest.ParseSimpleDXFFile (0 ms)
...
[----------] 13 tests from CDXFParserTest (15 ms total)

[----------] 15 tests from WfileDxfTest
[ RUN      ] WfileDxfTest.ConstructorWithValidFile
[       OK ] WfileDxfTest.ConstructorWithValidFile (0 ms)
...
[----------] 15 tests from WfileDxfTest (1 ms total)

[==========] 28 tests from 2 test suites ran. (16 ms total)
[  PASSED  ] 28 tests.
```

### Troubleshooting

**Issue: Google Test download fails**
- Ensure you have an internet connection during the first build
- Check firewall settings if behind a corporate network
- The googletest source is downloaded to `build/tests/googletest-src`

**Issue: Tests fail to find fixture files**
- Verify that the `fixtures` folder was copied to `build/tests/fixtures`
- Check file permissions on the DXF fixture files

**Issue: Linker errors with pthread (Linux)**
- Ensure pthread is available: `sudo apt-get install libpthread-stubs0-dev` (Debian/Ubuntu)

**Issue: Tests crash on entity access**
- Verify the DXF file being parsed contains the expected entity types
- Check that layer names match exactly (case-sensitive)

## Usage Example

```cpp
#include "dxfparser.h"

// Open and parse a DXF file
wfileDxf dxf(L"path/to/your/file.dxf");

// Get all layers with entity counts
map<wstring, wstring> layers;
dxf.classify_layer(layers);

// Get specific entities from a layer
vector<shared_ptr<IDxfObject>> entities;
dxf.get_layer(L"Layer1", entities);

// Process entities
for (auto& obj : entities) {
    switch (obj->type) {
        case DXFLINE: {
            auto line = dynamic_pointer_cast<CDxfLine>(obj);
            // Access line->start, line->end
            break;
        }
        case DXFARC: {
            auto arc = dynamic_pointer_cast<CDxfArc>(obj);
            // Access arc->center, arc->radius, arc->start_ang, arc->end_ang
            break;
        }
        case DXFCIRCLE: {
            auto circle = dynamic_pointer_cast<CDxfCircle>(obj);
            // Access circle->center, circle->radius
            break;
        }
    }
}
```

## Key Features

1. **Minimal Footprint**: Only includes DXF parsing code, excludes DWG readers
2. **Wide String Support**: Uses `wstring` for Unicode file paths and layer names
3. **Smart Pointers**: Uses `std::shared_ptr` for automatic memory management
4. **Layer-Based Organization**: Entities are automatically grouped by layer
5. **Type Safety**: Entity types are clearly distinguished via enum and inheritance

## License Note

The original libdxfrw library is licensed under GNU GPL v2 or later. 
Your derivative work (this DLL) must also be distributed under GPL unless 
you obtain a separate commercial license from the copyright holder.

## Supported DXF Versions

- R12 (AC1009)
- R13 (AC1012)
- R14 (AC1014)
- AutoCAD 2000-2018 (AC1015 - AC1032)

Both ASCII and binary DXF formats are supported.
