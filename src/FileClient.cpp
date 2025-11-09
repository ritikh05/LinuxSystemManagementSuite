#include "FileClient.h"
#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

namespace FileClient {

void connectToServer(const std::string &ip, int port, const std::string &savePath) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address / Address not supported\n";
        close(sock);
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        return;
    }

    std::ofstream out(savePath, std::ios::binary);
    if (!out) {
        std::cerr << "Cannot open file for writing: " << savePath << "\n";
        close(sock);
        return;
    }

    ssize_t bytes;
    while ((bytes = read(sock, buffer, sizeof(buffer))) > 0) {
        out.write(buffer, bytes);
    }

    std::cout << "File received successfully -> " << savePath << "\n";

    out.close();
    close(sock);
}

} // namespace FileClient
