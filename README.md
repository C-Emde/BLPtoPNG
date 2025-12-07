# BLP to PNG Converter

A fast C++ converter for Blizzard's BLP2 texture format to PNG images.

## Features

- Supports BLP2 format (used in World of Warcraft and other Blizzard games)
- Multiple compression formats:
  - Palettized (RAW1) with 1-bit, 4-bit, and 8-bit alpha
  - DXT1/DXT3/DXT5 compression
  - Uncompressed (RAW3)
- Batch conversion of entire folders
- Fast and lightweight

## Building

### Windows (Visual Studio)

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Windows (MinGW)

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
cmake --build .
```

### Linux/Mac

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

### Interactive Mode (Recommended)

Simply run the program without arguments and it will prompt you for folders:

```bash
blptopng
```

You'll be prompted to enter:
1. **Input folder** - Path to folder containing .blp files
2. **Output folder** - Path for .png files (press Enter to use the same folder as input)

The program handles paths with spaces and automatically strips quotes.

### Command-Line Mode

You can also use command-line arguments:

```bash
# Convert to same folder
blptopng <input_folder>

# Convert to different folder
blptopng <input_folder> <output_folder>
```

### Examples

```bash
# Interactive mode - just run it
blptopng

# Convert all BLP files in the current directory
blptopng .

# Convert BLP files from textures folder to output folder
blptopng textures output

# Convert with specific paths
blptopng "C:\WoW\Textures" "C:\Converted"
```

## Supported Formats

- BLP2 version 1
- Compression types:
  - Type 1: Palettized (256 color palette)
  - Type 2: DXT1, DXT3, DXT5
  - Type 3: Uncompressed RGBA
- Alpha depths: 0-bit, 1-bit, 4-bit, 8-bit

## Dependencies

- C++17 compiler
- CMake 3.15 or higher
- stb_image_write.h (included)

## License

This project uses stb_image_write.h which is public domain/MIT licensed.

## Credits

Based on the BLP format specification from Blizzard Entertainment.
Reference implementation: https://github.com/Pinta365/blp
