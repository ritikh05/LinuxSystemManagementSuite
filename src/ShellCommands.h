#pragma once
#include <string>

namespace Shell {
    void cmd_help();
    void cmd_exit();
    void cmd_explore(const std::string &args);
    void cmd_monitor(const std::string &args);
    void cmd_start_server(const std::string &args);
    void cmd_connect_client(const std::string &args);
    void cmd_maintenance(const std::string &args);
    void cmd_copy(const std::string &args);
    void cmd_delete(const std::string &args);
    void cmd_create(const std::string &args);
    void cmd_search(const std::string &args);

}
