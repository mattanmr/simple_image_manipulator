#ifndef IMAGE_MANIPULATOR_IMAGE_PROCESSOR_HPP
#define IMAGE_MANIPULATOR_IMAGE_PROCESSOR_HPP

#include <filesystem>
#include <memory>
#include <string>

namespace image_manipulator {

/**
 * @brief Custom deleter for stb_image data
 */
struct STBImageDeleter {
    void operator()(unsigned char* ptr) const;
};

using ImageDataPtr = std::unique_ptr<unsigned char[], STBImageDeleter>;

/**
 * @brief Processes images with various filters
 */
class ImageProcessor {
public:
    ImageProcessor() = default;
    
    /**
     * @brief Process an image with negative filter
     * @param input_path Path to input image
     * @param output_path Path to save output image
     * @return true if successful, false otherwise
     * @throws std::runtime_error on processing errors
     */
    bool processImageNegative(const std::filesystem::path& input_path,
                              const std::filesystem::path& output_path);
    
    /**
     * @brief Get information about the last processed image
     * @param width Output parameter for image width
     * @param height Output parameter for image height
     * @param channels Output parameter for number of channels
     */
    void getLastImageInfo(int& width, int& height, int& channels) const;

private:
    int last_width_ = 0;
    int last_height_ = 0;
    int last_channels_ = 0;
    
    /**
     * @brief Load image from file
     * @param file_path Path to image file
     * @param width Output parameter for width
     * @param height Output parameter for height
     * @param channels Output parameter for channels
     * @return Smart pointer to image data
     * @throws std::runtime_error if load fails
     */
    ImageDataPtr loadImage(const std::filesystem::path& file_path,
                          int& width, int& height, int& channels);
    
    /**
     * @brief Apply negative filter to image data
     * @param data Pointer to image data
     * @param width Image width
     * @param height Image height
     * @param channels Number of color channels
     */
    void applyNegativeFilter(unsigned char* data, int width, int height, int channels);
    
    /**
     * @brief Save image to file
     * @param file_path Path to save image
     * @param data Pointer to image data
     * @param width Image width
     * @param height Image height
     * @param channels Number of color channels
     * @return true if successful, false otherwise
     * @throws std::runtime_error if save fails
     */
    bool saveImage(const std::filesystem::path& file_path,
                  const unsigned char* data,
                  int width, int height, int channels);
};

} // namespace image_manipulator

#endif // IMAGE_MANIPULATOR_IMAGE_PROCESSOR_HPP
