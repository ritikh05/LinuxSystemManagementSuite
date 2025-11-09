#include "FileExplorer.h"
#include <iostream>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace FileExplorer {

void listFiles(const std::string &path) {
    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            std::cout << (entry.is_directory() ? "[DIR]  " : "       ")
                      << entry.path().filename().string() << '\n';
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}

bool copyFile(const std::string &src, const std::string &dest) {
    try {
        fs::copy(fs::absolute(src), fs::absolute(dest), fs::copy_options::overwrite_existing);
        return true;
    } catch (...) {
        return false;
    }
}

bool deleteFile(const std::string &path) {
    try {
        return fs::remove(path);
    } catch (...) {
        return false;
    }
}

bool createFile(const std::string &path) {
    std::ofstream file(path);
    return file.good();
}

void searchFile(const std::string &dir, const std::string &keyword) {
    try {
        for (const auto &entry : fs::recursive_directory_iterator(dir)) {
            if (entry.path().filename().string().find(keyword) != std::string::npos)
                std::cout << entry.path().string() << '\n';
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << '\n';
    }
}

} // namespace FileExplorer
