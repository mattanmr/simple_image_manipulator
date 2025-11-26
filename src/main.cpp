#include "image_manipulator/file_handler.hpp"
#include "image_manipulator/image_processor.hpp"
#include <iostream>
#include <chrono>
#include <iomanip>

// ANSI color codes for colored console output
#ifdef _WIN32
#include <windows.h>
void enableWindowsConsoleColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#else
void enableWindowsConsoleColors() {}
#endif

namespace color {
    const std::string RESET = "\033[0m";
    const std::string GREEN = "\033[32m";
    const std::string RED = "\033[31m";
    const std::string YELLOW = "\033[33m";
    const std::string CYAN = "\033[36m";
    const std::string BOLD = "\033[1m";
}

int main(int argc, char* argv[]) {
    // Enable colored output on Windows
    enableWindowsConsoleColors();
    
    std::cout << color::BOLD << color::CYAN 
              << "================================" << std::endl
              << "  Image Negative Filter Tool" << std::endl
              << "================================" << color::RESET << std::endl << std::endl;
    
    try {
        // Set up directories
        std::string input_dir = "input";
        std::string output_dir = "output";
        
        // Allow command line arguments for custom directories
        if (argc >= 2) {
            input_dir = argv[1];
        }
        if (argc >= 3) {
            output_dir = argv[2];
        }
        
        std::cout << "Input directory:  " << input_dir << std::endl;
        std::cout << "Output directory: " << output_dir << std::endl << std::endl;
        
        // Initialize file handler
        std::cout << color::BOLD << "Step 1: Scanning input directory..." << color::RESET << std::endl;
        image_manipulator::FileHandler file_handler(input_dir, output_dir);
        
        // Scan for valid images
        auto image_files = file_handler.scanInputDirectory();
        
        if (image_files.empty()) {
            std::cout << color::YELLOW << "No valid image files found in '" << input_dir << "'." << color::RESET << std::endl;
            std::cout << "Supported formats: PNG, JPG, JPEG, BMP" << std::endl;
            std::cout << "\nPlease add some image files to the input directory and try again." << std::endl;
            return 0;
        }
        
        std::cout << color::GREEN << "✓ Found " << image_files.size() 
                  << " valid image file(s)" << color::RESET << std::endl << std::endl;
        
        // Process images
        std::cout << color::BOLD << "Step 2: Processing images..." << color::RESET << std::endl;
        
        image_manipulator::ImageProcessor processor;
        int successful = 0;
        int failed = 0;
        
        auto start_time = std::chrono::high_resolution_clock::now();
        
        for (size_t i = 0; i < image_files.size(); ++i) {
            const auto& input_path = image_files[i];
            auto output_path = file_handler.generateOutputPath(input_path, "_negative");
            
            // Display progress
            std::cout << "[" << (i + 1) << "/" << image_files.size() << "] "
                      << "Processing: " << color::CYAN << input_path.filename().string() 
                      << color::RESET << std::endl;
            
            // Process the image
            bool success = processor.processImageNegative(input_path, output_path);
            
            if (success) {
                int width, height, channels;
                processor.getLastImageInfo(width, height, channels);
                
                std::cout << "  " << color::GREEN << "✓ Success" << color::RESET 
                          << " (" << width << "x" << height << ", " 
                          << channels << " channel(s))" << std::endl;
                std::cout << "  Output: " << output_path.filename().string() << std::endl;
                successful++;
            } else {
                std::cout << "  " << color::RED << "✗ Failed" << color::RESET << std::endl;
                failed++;
            }
            
            std::cout << std::endl;
        }
        
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        // Print summary
        std::cout << color::BOLD << "Step 3: Summary" << color::RESET << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "Total processed:  " << image_files.size() << std::endl;
        std::cout << color::GREEN << "Successful:       " << successful << color::RESET << std::endl;
        
        if (failed > 0) {
            std::cout << color::RED << "Failed:           " << failed << color::RESET << std::endl;
        }
        
        std::cout << "Time elapsed:     " << duration.count() << " ms" << std::endl;
        std::cout << "================================" << std::endl << std::endl;
        
        if (successful > 0) {
            std::cout << color::GREEN << color::BOLD 
                      << "✓ Processing complete! Check the '" << output_dir 
                      << "' directory for results." << color::RESET << std::endl;
        }
        
        return (failed == 0) ? 0 : 1;
        
    } catch (const std::exception& e) {
        std::cerr << std::endl << color::RED << color::BOLD 
                  << "✗ Fatal Error: " << color::RESET << e.what() << std::endl;
        return 1;
    }
}
