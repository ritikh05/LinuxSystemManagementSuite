#include "ShellCommands.h"
#include "FileExplorer.h"
#include <iostream>
#include <cstdlib>
#include <sstream>
#include "SystemMonitor.h"
#include "FileServer.h"
#include "FileClient.h"

namespace Shell {

void cmd_help() {
    std::cout << "Linux System Management Suite - commands:\n"
              << "  help                      Show this help\n"
              << "  exit                      Exit the shell\n"
              << "  explore <path>            Open file explorer (stub)\n"
              << "  monitor                   Start system monitor (stub)\n"
              << "  start-server              Start file sharing server (stub)\n"
              << "  connect-client <IP>       Connect to file server (stub)\n"
              << "  maintenance               Run maintenance menu (stub)\n";
}

void cmd_exit() {
    std::cout << "Exiting LSMS shell. Bye!\n";
}

void cmd_explore(const std::string &args) {
std::string path = args.empty() ? "." : args;
FileExplorer::listFiles(path);

}

void cmd_monitor(const std::string &args) {
SystemMonitor::showStats();
    }

void cmd_start_server(const std::string &args) {
    std::istringstream iss(args);
    int port;
    std::string filePath;
    iss >> port >> filePath;

    if (port == 0 || filePath.empty()) {
        std::cout << "Usage: start-server <port> <filePath>\n";
        return;
    }

    FileServer::startServer(port, filePath);
}


void cmd_connect_client(const std::string &args) {
    std::istringstream iss(args);
    std::string ip, filePath;
    int port;
    iss >> ip >> port >> filePath;

    if (ip.empty() || port == 0 || filePath.empty()) {
        std::cout << "Usage: connect-client <IP> <port> <savePath>\n";
        return;
    }

    FileClient::connectToServer(ip, port, filePath);
}

void cmd_maintenance(const std::string &args) {
    std::cout << "[maintenance] Running maintenance scripts (stub)...\n";
    // Later we'll call scripts/maintenance_menu.sh here.
}

void cmd_copy(const std::string &args) {
    std::istringstream iss(args);
    std::string src, dest;
    iss >> src >> dest;
    if (src.empty() || dest.empty()) {
        std::cout << "Usage: copy <source> <destination>\n";
        return;
    }
    if (FileExplorer::copyFile(src, dest))
        std::cout << "File copied successfully.\n";
    else
        std::cout << "Failed to copy file.\n";
}

void cmd_delete(const std::string &args) {
    if (args.empty()) {
        std::cout << "Usage: delete <filename>\n";
        return;
    }
    if (FileExplorer::deleteFile(args))
        std::cout << "File deleted successfully.\n";
    else
        std::cout << "Failed to delete file.\n";
}

void cmd_create(const std::string &args) {
    if (args.empty()) {
        std::cout << "Usage: create <filename>\n";
        return;
    }
    if (FileExplorer::createFile(args))
        std::cout << "File created successfully.\n";
    else
        std::cout << "Failed to create file.\n";
}

void cmd_search(const std::string &args) {
    if (args.empty()) {
        std::cout << "Usage: search <keyword>\n";
        return;
    }
    FileExplorer::searchFile(".", args);
}

} // namespace Shell
