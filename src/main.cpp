#include "BLPReader.h"
#include <iostream>
#include <filesystem>
#include <string>
#include <vector>

namespace fs = std::filesystem;

void printUsage(const char* programName) {
    std::cout << "BLP to PNG Converter\n";
    std::cout << "Usage: " << programName << " <input_folder> [output_folder]\n\n";
    std::cout << "Arguments:\n";
    std::cout << "  input_folder   - Path to folder containing .blp files\n";
    std::cout << "  output_folder  - (Optional) Path to output folder for .png files\n";
    std::cout << "                   If not specified, PNG files will be saved in the input folder\n";
}

std::vector<fs::path> findBLPFiles(const fs::path& folderPath) {
    std::vector<fs::path> blpFiles;

    if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
        std::cerr << "Error: '" << folderPath << "' is not a valid directory\n";
        return blpFiles;
    }

    for (const auto& entry : fs::directory_iterator(folderPath)) {
        if (entry.is_regular_file()) {
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext == ".blp") {
                blpFiles.push_back(entry.path());
            }
        }
    }

    return blpFiles;
}

bool convertBLPtoPNG(const fs::path& inputPath, const fs::path& outputPath) {
    BLP::BLPImage image;

    if (!image.load(inputPath.string())) {
        std::cerr << "  Error: Failed to load BLP file\n";
        return false;
    }

    if (!image.save(outputPath.string())) {
        std::cerr << "  Error: Failed to save PNG file\n";
        return false;
    }

    return true;
}

std::string getUserInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);

    // Trim leading/trailing whitespace and quotes
    size_t start = input.find_first_not_of(" \t\"");
    size_t end = input.find_last_not_of(" \t\"");

    if (start == std::string::npos) {
        return "";
    }

    return input.substr(start, end - start + 1);
}

int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << "       BLP to PNG Converter\n";
    std::cout << "========================================\n\n";

    fs::path inputFolder;
    fs::path outputFolder;

    // Interactive mode
    if (argc < 2) {
        std::string inputPath = getUserInput("Enter input folder path: ");

        if (inputPath.empty()) {
            std::cerr << "Error: Input folder cannot be empty\n";
            return 1;
        }

        inputFolder = inputPath;

        std::string outputPath = getUserInput("Enter output folder path (or press Enter to use input folder): ");

        if (outputPath.empty()) {
            outputFolder = inputFolder;
            std::cout << "Using input folder for output\n";
        } else {
            outputFolder = outputPath;
        }
    }
    // Command-line mode
    else if (argc == 2 || argc == 3) {
        inputFolder = argv[1];
        outputFolder = (argc == 3) ? fs::path(argv[2]) : inputFolder;
    }
    else {
        printUsage(argv[0]);
        return 1;
    }

    std::cout << "\n";

    if (!fs::exists(inputFolder) || !fs::is_directory(inputFolder)) {
        std::cerr << "Error: Input folder '" << inputFolder << "' does not exist or is not a directory\n";
        return 1;
    }

    if (argc == 3) {
        if (!fs::exists(outputFolder)) {
            try {
                fs::create_directories(outputFolder);
                std::cout << "Created output folder: " << outputFolder << "\n";
            } catch (const fs::filesystem_error& e) {
                std::cerr << "Error: Failed to create output folder: " << e.what() << "\n";
                return 1;
            }
        }
    }

    std::vector<fs::path> blpFiles = findBLPFiles(inputFolder);

    if (blpFiles.empty()) {
        std::cout << "No .blp files found in '" << inputFolder << "'\n";
        return 0;
    }

    std::cout << "Found " << blpFiles.size() << " BLP file(s)\n\n";

    int successCount = 0;
    int failureCount = 0;

    for (const auto& blpPath : blpFiles) {
        std::cout << "Converting: " << blpPath.filename().string();

        fs::path outputPath = outputFolder / blpPath.stem();
        outputPath.replace_extension(".png");

        if (convertBLPtoPNG(blpPath, outputPath)) {
            std::cout << " -> " << outputPath.filename().string() << " [OK]\n";
            successCount++;
        } else {
            std::cout << " [FAILED]\n";
            failureCount++;
        }
    }

    std::cout << "\nConversion complete!\n";
    std::cout << "Success: " << successCount << "\n";
    std::cout << "Failed: " << failureCount << "\n";

    return (failureCount > 0) ? 1 : 0;
}
