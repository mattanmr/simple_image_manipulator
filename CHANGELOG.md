# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- `run.bat` convenience script for easy execution on Windows
- `.gitkeep` files to track empty input/output directories
- Updated `.gitignore` to exclude input/output folder contents while preserving directories

## [1.0.0] - 2025-11-26

### Added
- Initial release of Simple Image Manipulator
- Support for PNG, JPG, and BMP image formats
- Negative color filter implementation
- Batch processing of images from input folder
- Image validation and corruption detection
- Colored console output with progress tracking
- Error handling for common edge cases
- Cross-platform support (Windows, Linux, macOS)
- CMake build system
- Comprehensive README with usage examples
- MIT License
- Contributing guidelines

### Technical Details
- Uses stb_image for image decoding
- Uses stb_image_write for image encoding
- C++17 standard with std::filesystem
- RAII-based memory management with smart pointers
- Exception-based error handling

[Unreleased]: https://github.com/yourusername/simple_image_manipulator/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/yourusername/simple_image_manipulator/releases/tag/v1.0.0
