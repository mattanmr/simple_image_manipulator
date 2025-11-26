#ifndef IMAGE_MANIPULATOR_FILE_HANDLER_HPP
#define IMAGE_MANIPULATOR_FILE_HANDLER_HPP

#include <filesystem>
#include <string>
#include <vector>

namespace image_manipulator {

/**
 * @brief Handles file system operations for image processing
 */
class FileHandler {
public:
    /**
     * @brief Construct a new File Handler object
     * @param input_dir Path to input directory
     * @param output_dir Path to output directory
     */
    FileHandler(const std::string& input_dir, const std::string& output_dir);
    
    /**
     * @brief Scan the input directory for valid image files
     * @return Vector of paths to valid image files
     */
    std::vector<std::filesystem::path> scanInputDirectory();
    
    /**
     * @brief Validate if a file is a supported image format
     * @param file_path Path to the file to validate
     * @return true if valid image file, false otherwise
     */
    bool isValidImageFile(const std::filesystem::path& file_path);
    
    /**
     * @brief Generate output file path with suffix
     * @param input_path Input file path
     * @param suffix Suffix to add before extension (default: "_negative")
     * @return Output file path
     */
    std::filesystem::path generateOutputPath(const std::filesystem::path& input_path,
                                             const std::string& suffix = "_negative");
    
    /**
     * @brief Get the input directory path
     * @return Const reference to input directory path
     */
    const std::filesystem::path& getInputDir() const { return input_dir_; }
    
    /**
     * @brief Get the output directory path
     * @return Const reference to output directory path
     */
    const std::filesystem::path& getOutputDir() const { return output_dir_; }

private:
    std::filesystem::path input_dir_;
    std::filesystem::path output_dir_;
    
    /**
     * @brief Check if file extension is supported
     * @param extension File extension to check
     * @return true if supported, false otherwise
     */
    bool isSupportedExtension(const std::string& extension);
};

} // namespace image_manipulator

#endif // IMAGE_MANIPULATOR_FILE_HANDLER_HPP
