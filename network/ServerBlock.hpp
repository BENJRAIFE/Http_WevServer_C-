#ifndef SERVERBLOCK_HPP
# define SERVERBLOCK_HPP

#include "../header/class_header.hpp"
#include "LocationBlock.hpp"

class ServerBlock {
    private:
        std::string _host;
        std::vector<int> _ports;
        std::vector<std::string> _server_names;
        std::string _root;
        std::vector<std::string> _index_files;
        std::map<int, std::string> _error_pages;
        size_t _client_max_body_size;
        std::vector<LocationBlock> _locations;

        bool fileExists(const std::string& path) const;
    public:
        ServerBlock();
        ~ServerBlock();

        ServerBlock(const ServerBlock& other);

        ServerBlock& operator=(const ServerBlock& other);

        void setHost(const std::string& host);
        void addPort(int port);
        void addServerName(const std::string& name);
        void setRoot(const std::string& root);
        void addIndexFile(const std::string& index);
        void addErrorPage(int code, const std::string& page);
        void setClientMaxBodySize(size_t size);
        void addLocation(const LocationBlock& location);

        const std::string& getHost() const;
        const std::vector<int>& getPorts() const;
        const std::vector<std::string>& getServerNames() const;
        const std::string& getRoot() const;
        const std::vector<std::string>& getIndexFiles() const;
        const std::map<int, std::string>& getErrorPages() const;
        size_t getClientMaxBodySize() const;
        const std::vector<LocationBlock>& getLocations() const;

        void applyServerDefaultsToLocations();
        void setDefaultErrorPages();

        bool validateErrorPages(size_t line_num = 0) const;
        std::string getErrorPagePath(int error_code) const;

        void ensureDefaultErrorPages();
        void clearErrorPage(int code);
};

#endif
