#include "image_manipulator/file_handler.hpp"
#include <algorithm>
#include <iostream>

namespace image_manipulator {

FileHandler::FileHandler(const std::string& input_dir, const std::string& output_dir)
    : input_dir_(input_dir), output_dir_(output_dir) {
    
    // Create output directory if it doesn't exist
    if (!std::filesystem::exists(output_dir_)) {
        std::filesystem::create_directories(output_dir_);
        std::cout << "Created output directory: " << output_dir_ << std::endl;
    }
}

std::vector<std::filesystem::path> FileHandler::scanInputDirectory() {
    std::vector<std::filesystem::path> valid_images;
    
    if (!std::filesystem::exists(input_dir_)) {
        throw std::runtime_error("Input directory does not exist: " + input_dir_.string());
    }
    
    if (!std::filesystem::is_directory(input_dir_)) {
        throw std::runtime_error("Input path is not a directory: " + input_dir_.string());
    }
    
    // Iterate through all files in the directory
    for (const auto& entry : std::filesystem::directory_iterator(input_dir_)) {
        if (entry.is_regular_file() && isValidImageFile(entry.path())) {
            valid_images.push_back(entry.path());
        }
    }
    
    return valid_images;
}

bool FileHandler::isValidImageFile(const std::filesystem::path& file_path) {
    // Check if file exists
    if (!std::filesystem::exists(file_path)) {
        return false;
    }
    
    // Check if it's a regular file
    if (!std::filesystem::is_regular_file(file_path)) {
        return false;
    }
    
    // Check extension
    std::string extension = file_path.extension().string();
    if (!isSupportedExtension(extension)) {
        return false;
    }
    
    // Check file size (basic corruption check - file shouldn't be empty)
    auto file_size = std::filesystem::file_size(file_path);
    if (file_size == 0) {
        std::cerr << "Warning: Empty file skipped: " << file_path.filename() << std::endl;
        return false;
    }
    
    // Basic size sanity check (< 500MB to avoid memory issues)
    const uintmax_t max_file_size = 500 * 1024 * 1024; // 500MB
    if (file_size > max_file_size) {
        std::cerr << "Warning: File too large (>" << (max_file_size / 1024 / 1024) 
                  << "MB), skipped: " << file_path.filename() << std::endl;
        return false;
    }
    
    return true;
}

bool FileHandler::isSupportedExtension(const std::string& extension) {
    // Convert to lowercase for case-insensitive comparison
    std::string ext_lower = extension;
    std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    return ext_lower == ".png" || 
           ext_lower == ".jpg" || 
           ext_lower == ".jpeg" || 
           ext_lower == ".bmp";
}

std::filesystem::path FileHandler::generateOutputPath(
    const std::filesystem::path& input_path,
    const std::string& suffix) {
    
    std::string filename = input_path.stem().string();
    std::string extension = input_path.extension().string();
    
    // Create output filename: original_name + suffix + extension
    std::string output_filename = filename + suffix + extension;
    
    return output_dir_ / output_filename;
}

} // namespace image_manipulator
