# Payday 2 Mod Doctor

A C++23 utility for managing and checking the health of Payday 2 mods.

## Features

### Planned Features
- Tree-sitter integration for Lua script analysis
- Hook/override collision detection
- Deprecated API usage detection
- Mod dependency checking

## Requirements

- C++23 compatible compiler (GCC 13+, Clang 16+, MSVC 2022+)
- CMake 3.20+
- nlohmann/json

## Building

### Linux/macOS

```bash
sudo apt-get install build-essential cmake

mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

### Windows (MSVC)

```bash
mkdir build && cd build
cmake --build . --config Release
```

## Usage

```bash
./pd2_mod_doc --list-mods /path/to/PAYDAY2/mods
```

## License

MIT License - feel free to use and modify as needed.