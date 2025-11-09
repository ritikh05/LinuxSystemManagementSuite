#pragma once
#include <string>

namespace FileClient {
    void connectToServer(const std::string &ip, int port, const std::string &savePath);
}
