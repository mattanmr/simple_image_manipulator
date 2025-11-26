# Contributing to Simple Image Manipulator

Thank you for considering contributing to Simple Image Manipulator! This document provides guidelines and instructions for contributing.

## Code of Conduct

This project follows a standard Code of Conduct. Please be respectful and constructive in all interactions.

## How to Contribute

### Reporting Bugs

If you find a bug, please open an issue with:

1. **Clear title** describing the problem
2. **Steps to reproduce** the issue
3. **Expected behavior** vs actual behavior
4. **Environment details**: OS, compiler version, CMake version
5. **Sample images** if relevant (but avoid large files)

### Suggesting Features

Feature requests are welcome! Please include:

1. **Use case**: Why is this feature needed?
2. **Proposed solution**: How should it work?
3. **Alternatives considered**: Other approaches you've thought about

### Submitting Pull Requests

1. **Fork the repository** and create a new branch:
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes** following the code style guidelines below

3. **Test thoroughly**:
   - Build on your platform
   - Test with various image formats
   - Verify edge cases are handled

4. **Commit with clear messages**:
   ```bash
   git commit -m "Add feature: brief description"
   ```

5. **Push to your fork** and create a Pull Request

6. **Respond to feedback** from reviewers

## Code Style Guidelines

### C++ Style

- **C++17 features**: Use modern C++ where appropriate
- **Naming conventions**:
  - Classes/Structs: `PascalCase` (e.g., `ImageProcessor`)
  - Functions/Methods: `camelCase` (e.g., `processImage()`)
  - Variables: `snake_case` (e.g., `image_data`)
  - Constants: `UPPER_SNAKE_CASE` (e.g., `MAX_IMAGE_SIZE`)
  - Private members: trailing underscore `member_name_`

- **Formatting**:
  - Indentation: 4 spaces (no tabs)
  - Braces: Opening brace on same line
  - Line length: Max 100 characters
  - Comments: Use `//` for single-line, `/* */` for multi-line

- **Best practices**:
  - Prefer `std::` containers over raw arrays
  - Use smart pointers (`std::unique_ptr`, `std::shared_ptr`)
  - RAII for resource management
  - `const` correctness
  - Avoid `using namespace std;` in headers

### Example Code Style

```cpp
#include <iostream>
#include <memory>
#include <vector>

class ImageProcessor {
public:
    ImageProcessor(int width, int height);
    ~ImageProcessor() = default;
    
    bool processImage(const std::string& filename);
    
private:
    int width_;
    int height_;
    std::vector<unsigned char> data_;
    
    void applyNegativeFilter();
};

bool ImageProcessor::processImage(const std::string& filename) {
    if (filename.empty()) {
        std::cerr << "Error: Empty filename provided" << std::endl;
        return false;
    }
    
    // Process image...
    return true;
}
```

## File Organization

- **Headers** (`.hpp`): Place in `include/image_manipulator/`
- **Implementation** (`.cpp`): Place in `src/`
- **External libraries**: Place in `external/`
- **Documentation**: Update relevant `.md` files

## Testing Guidelines

Before submitting a PR:

1. **Compile without warnings**:
   ```bash
   cmake -DCMAKE_BUILD_TYPE=Release ..
   cmake --build . --config Release
   ```

2. **Test with various images**:
   - Different formats (PNG, JPG, BMP)
   - Different sizes (small, medium, large)
   - Edge cases (1x1 pixel, very large images)
   - Invalid files

3. **Verify error handling**:
   - Missing input folder
   - Empty input folder
   - Corrupted images
   - Permission issues

## Adding New Features

When adding a new filter or feature:

1. **Create new class/function** in appropriate file
2. **Update CMakeLists.txt** if adding new files
3. **Update README.md** with usage instructions
4. **Add to CHANGELOG.md** under [Unreleased]
5. **Keep it simple**: Match the project's beginner-friendly approach

### Example: Adding a Grayscale Filter

1. Add method to `image_processor.hpp`:
   ```cpp
   void applyGrayscaleFilter(unsigned char* data, int width, int height, int channels);
   ```

2. Implement in `image_processor.cpp`:
   ```cpp
   void ImageProcessor::applyGrayscaleFilter(unsigned char* data, 
                                              int width, int height, 
                                              int channels) {
       // Implementation...
   }
   ```

3. Update main.cpp to offer the filter as an option

4. Document in README.md

## Documentation

- **Code comments**: Explain *why*, not *what*
- **README updates**: Keep usage examples current
- **API documentation**: Consider adding Doxygen-style comments for public APIs

## Questions?

If you have questions about contributing, feel free to:

- Open an issue with the `question` label
- Check existing issues and pull requests
- Review the README for project philosophy

## Recognition

Contributors will be acknowledged in:

- GitHub contributors page
- CHANGELOG.md for significant contributions
- Project README if desired

Thank you for contributing! 🎉
