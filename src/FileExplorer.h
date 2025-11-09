#pragma once
#include <string>

namespace FileExplorer {
    void listFiles(const std::string &path);
    bool copyFile(const std::string &src, const std::string &dest);
    bool deleteFile(const std::string &path);
    bool createFile(const std::string &path);
    void searchFile(const std::string &dir, const std::string &keyword);
}
