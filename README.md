# Simple Image Manipulator

A beginner-friendly C++ project that applies color transformations to images. Perfect for learning modern C++ practices including file I/O, image processing, and error handling.

## Features

- **Multi-Format Support**: Reads and writes PNG, JPG, and BMP images
- **Image Validation**: Checks for corrupted or invalid image files
- **Negative Filter**: Inverts RGB color values for a negative effect
- **Batch Processing**: Processes all images in the input folder automatically
- **Progress Tracking**: Console output with colored status indicators
- **Error Handling**: Graceful handling of edge cases with detailed error messages

## Prerequisites

- **C++17 compatible compiler** (MSVC 2019+, GCC 7+, or Clang 5+)
- **CMake 3.15 or higher**
- **Windows, Linux, or macOS**

## Building the Project

### Windows (Visual Studio)

```powershell
# Create build directory
mkdir build
cd build

# Generate Visual Studio project
cmake ..

# Build the project
cmake --build . --config Release

# Or open the .sln file in Visual Studio and build from there
```

### Windows (MinGW)

```powershell
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

### Quick Start (Windows)

1. Place images in the `input/` folder (PNG, JPG, or BMP format)
2. Double-click `run.bat` in the project root, or run from PowerShell:
   ```powershell
   .\run.bat
   ```
3. Find processed images in the `output/` folder with `_negative` suffix

### Manual Execution

Run the executable from the project root directory:
```powershell
# Windows
.\build\Release\simple_image_manipulator.exe

# Linux/macOS
./build/simple_image_manipulator
```

**Note**: Always run from the project root directory so the program can find the `input/` and `output/` folders.

### Custom Input/Output Directories

You can specify custom directories as command-line arguments:
```powershell
.\build\Release\simple_image_manipulator.exe "C:\path\to\input" "C:\path\to\output"
```

### Example Output

```
===== Simple Image Manipulator =====
Scanning input folder...
Found 3 valid images to process

[1/3] Processing: photo.png...
  ✓ Successfully processed (1920x1080, RGB)
[2/3] Processing: landscape.jpg...
  ✓ Successfully processed (2560x1440, RGB)
[3/3] Processing: diagram.bmp...
  ✓ Successfully processed (800x600, RGB)

=====================================
Summary:
  ✓ Successful: 3
  ✗ Failed: 0
=====================================
```

## Project Structure

```
simple_image_manipulator/
├── CMakeLists.txt           # Build configuration
├── README.md                # This file
├── LICENSE                  # MIT License
├── CHANGELOG.md             # Version history
├── CONTRIBUTING.md          # Contribution guidelines
├── run.bat                  # Quick run script (Windows)
├── include/                 # Header files
│   └── image_manipulator/
│       ├── file_handler.hpp
│       └── image_processor.hpp
├── src/                     # Source files
│   ├── main.cpp
│   ├── file_handler.cpp
│   └── image_processor.cpp
├── external/                # Third-party libraries
│   └── stb/
│       ├── stb_image.h
│       └── stb_image_write.h
├── input/                   # Place images here
└── output/                  # Processed images go here
```

## How It Works

1. **File Scanning**: Uses `std::filesystem` to iterate through the `input/` directory
2. **Validation**: Checks file extensions, sizes, and attempts to load headers
3. **Loading**: Uses stb_image to decode PNG/JPG/BMP into raw pixel data
4. **Processing**: Applies negative filter by inverting each RGB channel: `new_value = 255 - old_value`
5. **Saving**: Uses stb_image_write to encode and save to `output/` folder
6. **Error Handling**: Try-catch blocks with detailed error messages for each step

## Supported Image Formats

| Format | Extensions | Read | Write |
|--------|-----------|------|-------|
| PNG    | .png      | ✓    | ✓     |
| JPEG   | .jpg, .jpeg | ✓  | ✓     |
| BMP    | .bmp      | ✓    | ✓     |

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Contributing

Contributions are welcome! Please read [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## Acknowledgments

- **stb_image** and **stb_image_write** by Sean Barrett - Single-header public domain image libraries
- Inspired by the need for simple, educational C++ projects

## Troubleshooting

### "Input directory does not exist"
- Run the executable from the project root directory (where `input/` and `output/` folders exist)
- Use `run.bat` on Windows to automatically run from the correct location
- Or provide absolute paths as command-line arguments

### "No images found in input folder"
- Ensure images are in the `input/` directory
- Check that files have supported extensions (.png, .jpg, .jpeg, .bmp)

### "Failed to load image"
- Image may be corrupted or in an unsupported format
- Try opening the image in another program to verify it's valid

### Build errors on Windows
- Ensure you're using Visual Studio 2019 or later for C++17 support
- Try running CMake from the "x64 Native Tools Command Prompt"

### Linux linking errors
- You may need to link the C++ filesystem library: add `-lstdc++fs` to your linker flags
- This is handled automatically by the CMakeLists.txt for GCC < 9

## Future Enhancements

- Additional filters (grayscale, brightness, contrast, blur)
- GUI interface
- Command-line arguments for filter selection
- Multi-threading for faster batch processing
- Support for additional formats (TIFF, WebP)

## Contact

For questions or suggestions, please open an issue on GitHub.
