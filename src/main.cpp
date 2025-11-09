#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "ShellCommands.h"

static std::vector<std::string> split_words(const std::string &line) {
    std::istringstream iss(line);
    std::vector<std::string> words;
    std::string w;
    while (iss >> w) words.push_back(w);
    return words;
}

int main() {
    std::cout << "Welcome to Linux System Management Suite (LSMS)\n";
    std::cout << "Type 'help' for commands.\n";

    bool running = true;
    while (running) {
        std::cout << "> ";
        std::string line;
        if (!std::getline(std::cin, line)) break;

        if (line.empty()) continue;
        auto words = split_words(line);
        std::string cmd = words[0];
        std::string args;
        if (line.size() > cmd.size()) {
            args = line.substr(line.find_first_not_of(' ', cmd.size()));
        }

        if (cmd == "help") {
            Shell::cmd_help();
        } else if (cmd == "exit") {
            Shell::cmd_exit();
            running = false;
        } else if (cmd == "explore") {
            Shell::cmd_explore(args);
        } else if (cmd == "monitor") {
            Shell::cmd_monitor(args);
        } else if (cmd == "start-server") {
            Shell::cmd_start_server(args);
        } else if (cmd == "connect-client") {
            Shell::cmd_connect_client(args);
        } else if (cmd == "maintenance") {
            Shell::cmd_maintenance(args);
        }
	  else if (cmd == "copy") {
    	    Shell::cmd_copy(args);
        } else if (cmd == "delete") {
            Shell::cmd_delete(args);
        } else if (cmd == "create") {
            Shell::cmd_create(args);
        } else if (cmd == "search") {
            Shell::cmd_search(args);
        }
        else {
            std::string sys = line + " 2>&1";
            std::cout << "[system] executing: " << line << "\n";
            int ret = system(sys.c_str());
            (void)ret;
        }
    }

    return 0;
}
