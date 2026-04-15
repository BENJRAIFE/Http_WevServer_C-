#include "header.hpp"




bool checkExtension(const std::string& filename) {
    return filename.size() >= 5 && filename.compare(filename.size() - 5, 5, ".conf") == 0;
}

std::string getDefaultConfig() {
    return "websit/f.conf";
}

int main(int ac, char **av)
{
    std::string configFile;

    if (ac == 1) {
        configFile = getDefaultConfig();
        std::cout << "Using default config file: !" << configFile << std::endl;
    }
    else if (ac == 2) {
        configFile = av[1];
        if (!checkExtension(configFile)) {
            std::cerr << "Error: Invalid configuration file extension for '" << configFile << "'" << std::endl;
            std::cerr << "Expected a file with a '.conf' extension." << std::endl;
            return 1;
        }
        std::cout << "Using Specified config file: !" << configFile << std::endl;
    }
    else {
        std::cerr << "Usage: " << av[0] << " [config_file]" << std::endl;
        std::cerr << "If no config_file is provided, a default configuration will be used." << std::endl;
        return 1;
    }

    ConfigParser parser(configFile);

    if (!parser.parse()) {
        std::cerr << "Failed to parse configuration file" << std::endl;
        return 1;
    }

    std::cout << "Successfully parsed configuration file" << std::endl;
    Manager http(parser.getServers());
    try
    {
        http.start_server();
        if (http.getSize() == 0)
            throw std::runtime_error("can not run any server");
        http.epoll_management();
    }
    catch(const std::runtime_error& e)
    {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
