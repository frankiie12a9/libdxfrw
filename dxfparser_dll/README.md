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
