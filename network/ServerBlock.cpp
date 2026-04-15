#include "ServerBlock.hpp"
#include "LocationBlock.hpp"
ServerBlock::ServerBlock()
            : _host("0.0.0.0"), _client_max_body_size(1024 * 1024 * 1024) {
}

ServerBlock::~ServerBlock() {}

ServerBlock::ServerBlock(const ServerBlock& other)
    : _host(other._host),
      _ports(other._ports),
      _server_names(other._server_names),
      _root(other._root),
      _index_files(other._index_files),
      _error_pages(other._error_pages),
      _client_max_body_size(other._client_max_body_size),
      _locations(other._locations) {
}

ServerBlock& ServerBlock::operator=(const ServerBlock& other) {
    if (this != &other) {
        _host = other._host;
        _ports = other._ports;
        _server_names = other._server_names;
        _root = other._root;
        _index_files = other._index_files;
        _error_pages = other._error_pages;
        _client_max_body_size = other._client_max_body_size;
        _locations = other._locations;
    }
    return *this;
}

void ServerBlock::applyServerDefaultsToLocations() {
    for (size_t i = 0; i < _locations.size(); i++) {
        LocationBlock& location = _locations[i];

        if (!location.hasRoot() && !_root.empty()) {
            location.setRoot(_root);
        }

        if (!location.hasIndex() && !_index_files.empty()) {
            location.setIndexFiles(_index_files);
        }
    }
}

void ServerBlock::ensureDefaultErrorPages() {
    if (_error_pages.empty()) {
        setDefaultErrorPages();
    }
}

bool ServerBlock::fileExists(const std::string& path) const {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

void ServerBlock::setDefaultErrorPages() {
    _error_pages[400] = "errorPage/400.html";
    _error_pages[401] = "errorPage/401.html";
    _error_pages[403] = "errorPage/403.html";
    _error_pages[404] = "errorPage/404.html";
    _error_pages[405] = "errorPage/405.html";
    _error_pages[408] = "errorPage/408.html";
    _error_pages[413] = "errorPage/413.html";
    _error_pages[414] = "errorPage/414.html";
    _error_pages[500] = "errorPage/500.html";
    _error_pages[501] = "errorPage/501.html";
    _error_pages[502] = "errorPage/502.html";
    _error_pages[503] = "errorPage/503.html";
    _error_pages[504] = "errorPage/504.html";
}

bool ServerBlock::validateErrorPages(size_t line_num) const {
    bool all_valid = true;

    for (std::map<int, std::string>::const_iterator it = _error_pages.begin();
         it != _error_pages.end(); ++it) {

        std::string full_path;
        if (it->second[0] == '/') {
            // Absolute path
            full_path = it->second;
        } else {
            // Relative to server root
            full_path = _root + "/" + it->second;
        }

        if (!fileExists(full_path)) {
            std::cerr << "Error: Error page file '" << full_path
                      << "' for code " << it->first
                      << " does not exist" << std::endl;
            if (line_num > 0) {
                std::cerr << "       At line " << line_num << std::endl;
            }
            all_valid = false;
        }
    }

    return all_valid;
}

std::string ServerBlock::getErrorPagePath(int error_code) const {
    std::map<int, std::string>::const_iterator it = _error_pages.find(error_code);
    if (it != _error_pages.end()) {
        return it->second;
    }

    // int error_class = error_code / 100;

    // for (it = _error_pages.begin(); it != _error_pages.end(); ++it) {
    //     if (it->first / 100 == error_class) {
    //         return it->second;
    //     }
    // }

    // if (error_class == 4) {
    //     if (_error_pages.find(400) != _error_pages.end()) return _error_pages.at(400);
    //     if (_error_pages.find(404) != _error_pages.end()) return _error_pages.at(404);
    // } else if (error_class == 5) {
    //     if (_error_pages.find(500) != _error_pages.end()) return _error_pages.at(500);
    // }

    // if (!_error_pages.empty()) {
    //     return _error_pages.begin()->second;
    // }
    return "";
}


void ServerBlock::setHost(const std::string& host) {
    _host = host;
}

void ServerBlock::addPort(int port) {
    _ports.push_back(port);
}

void ServerBlock::addServerName(const std::string& name) {
    _server_names.push_back(name);
}

void ServerBlock::setRoot(const std::string& root) {
    _root = root;
}

void ServerBlock::addIndexFile(const std::string& index) {
    _index_files.push_back(index);
}

void ServerBlock::addErrorPage(int code, const std::string& page) {
    clearErrorPage(code);
    _error_pages[code] = page;
}

void ServerBlock::setClientMaxBodySize(size_t size) {
    _client_max_body_size = size;
}

void ServerBlock::addLocation(const LocationBlock& location) {
  _locations.push_back(location);
}


const std::string& ServerBlock::getHost() const {
    return _host;
}

const std::vector<int>& ServerBlock::getPorts() const {
    return _ports;
}

const std::vector<std::string>& ServerBlock::getServerNames() const {
    return _server_names;
}

const std::string& ServerBlock::getRoot() const {
    return _root;
}

const std::vector<std::string>& ServerBlock::getIndexFiles() const {
    return _index_files;
}

const std::map<int, std::string>& ServerBlock::getErrorPages() const {
    return _error_pages;
}

size_t ServerBlock::getClientMaxBodySize() const {
    return _client_max_body_size;
}

const std::vector<LocationBlock>& ServerBlock::getLocations() const {
    return _locations;
}


void ServerBlock::clearErrorPage(int code) {
    _error_pages.erase(code);
}
