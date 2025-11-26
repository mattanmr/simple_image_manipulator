#include "image_manipulator/image_processor.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

#include <iostream>
#include <stdexcept>

namespace image_manipulator {

void STBImageDeleter::operator()(unsigned char* ptr) const {
    stbi_image_free(ptr);
}

ImageDataPtr ImageProcessor::loadImage(const std::filesystem::path& file_path,
                                       int& width, int& height, int& channels) {
    // Convert path to string
    std::string path_str = file_path.string();
    
    // Load image using stb_image
    unsigned char* data = stbi_load(path_str.c_str(), &width, &height, &channels, 0);
    
    if (data == nullptr) {
        std::string error_msg = "Failed to load image: " + path_str;
        const char* stbi_error = stbi_failure_reason();
        if (stbi_error) {
            error_msg += " (Reason: " + std::string(stbi_error) + ")";
        }
        throw std::runtime_error(error_msg);
    }
    
    // Validate loaded data
    if (width <= 0 || height <= 0 || channels <= 0) {
        stbi_image_free(data);
        throw std::runtime_error("Invalid image dimensions or channels: " + path_str);
    }
    
    // Wrap in smart pointer with custom deleter
    return ImageDataPtr(data);
}

void ImageProcessor::applyNegativeFilter(unsigned char* data, 
                                         int width, int height, int channels) {
    int total_pixels = width * height;
    int total_values = total_pixels * channels;
    
    // Apply negative filter: new_value = 255 - old_value
    // Only invert RGB channels, preserve alpha if present
    for (int i = 0; i < total_pixels; ++i) {
        int base_index = i * channels;
        
        // Invert RGB channels
        for (int c = 0; c < std::min(3, channels); ++c) {
            data[base_index + c] = 255 - data[base_index + c];
        }
        
        // Keep alpha channel unchanged if present (channel 4)
        // No modification needed as we only iterate through RGB
    }
}

bool ImageProcessor::saveImage(const std::filesystem::path& file_path,
                               const unsigned char* data,
                               int width, int height, int channels) {
    std::string path_str = file_path.string();
    std::string extension = file_path.extension().string();
    
    // Convert extension to lowercase
    std::transform(extension.begin(), extension.end(), extension.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    int result = 0;
    
    // Choose appropriate save function based on extension
    if (extension == ".png") {
        // PNG: stride_in_bytes = 0 means tightly packed
        result = stbi_write_png(path_str.c_str(), width, height, channels, data, 0);
    } else if (extension == ".jpg" || extension == ".jpeg") {
        // JPEG: quality = 90 (0-100, higher is better)
        result = stbi_write_jpg(path_str.c_str(), width, height, channels, data, 90);
    } else if (extension == ".bmp") {
        result = stbi_write_bmp(path_str.c_str(), width, height, channels, data);
    } else {
        throw std::runtime_error("Unsupported output format: " + extension);
    }
    
    if (result == 0) {
        throw std::runtime_error("Failed to save image: " + path_str);
    }
    
    return true;
}

bool ImageProcessor::processImageNegative(const std::filesystem::path& input_path,
                                          const std::filesystem::path& output_path) {
    try {
        // Load image
        int width, height, channels;
        ImageDataPtr image_data = loadImage(input_path, width, height, channels);
        
        // Store info for later retrieval
        last_width_ = width;
        last_height_ = height;
        last_channels_ = channels;
        
        // Apply negative filter
        applyNegativeFilter(image_data.get(), width, height, channels);
        
        // Save processed image
        saveImage(output_path, image_data.get(), width, height, channels);
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "  Error: " << e.what() << std::endl;
        return false;
    }
}

void ImageProcessor::getLastImageInfo(int& width, int& height, int& channels) const {
    width = last_width_;
    height = last_height_;
    channels = last_channels_;
}

} // namespace image_manipulator
