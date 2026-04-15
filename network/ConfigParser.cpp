#include "ConfigParser.hpp"

namespace exes {
    bool directoryExists(const std::string& path) {
        struct stat buffer;
        if (stat(path.c_str(), &buffer) != 0) {
            return false;
        }
        return S_ISDIR(buffer.st_mode);
    }
    bool fileExists(const std::string& path) {
        struct stat buffer;
        if (stat(path.c_str(), &buffer) != 0) {
            return false;
        }
        return S_ISREG(buffer.st_mode);
    }
    bool fileExist(const std::string& path) {
        struct stat buffer;
        return (stat((path.c_str()), &buffer) == 0);
    }
    bool isExecutable(const std::string& path) {
        return (access(path.c_str(), X_OK) == 0);
    }
    bool isReadable(const std::string& path) {
        return (access(path.c_str(), R_OK) == 0);
    }
    bool validateFile(const std::string& path, const std::string& directive, size_t line_num) {
        if (path.empty()) {
            return true;
        }

        if (!fileExists(path)) {
            std::cerr << "Error: " << directive << " file '" << path
                  << "' does not exist at line " << line_num + 1 << std::endl;
            return false;
        }

        if (!isReadable(path)) {
            std::cerr << "Error: " << directive << " file '" << path
                  << "' is not readable at line " << line_num + 1 << std::endl;
            return false;
        }

        return true;
    }
    std::string resolvePath(const std::string& base, const std::string& relative_path) {
        if (relative_path.empty()) return relative_path;

        if (relative_path[0] == '/') {
            return relative_path;
        }

        if (relative_path.find("./") == 0) {
            return relative_path;
        }

        if (base.empty()) {
            return relative_path;
        }

        std::string clean_base = base;
        while (!clean_base.empty() && clean_base[clean_base.size() - 1] == '/') {
            clean_base = clean_base.substr(0, clean_base.size() - 1);
        }

        return clean_base + "/" + relative_path;
    }
    bool validateDirectory(const std::string& path, const std::string& directive, size_t line_num) {
    if (path.empty()) {
        return true;
    }

    if (!directoryExists(path)) {
        std::cerr << "Error: " << directive << " directory '" << path
                  << "' does not exist at line " << line_num + 1 << std::endl;
        return false;
    }

    if (!isReadable(path)) {
        std::cerr << "Error: " << directive << " directory '" << path
                  << "' is not readable at line " << line_num + 1 << std::endl;
            return false;
        }

        return true;
    }
    bool isValidInterpreterPath(const std::string& path) {
        if (path.empty())
            return false;
        if (path[0] != '/')
            return false;
        if (!fileExist(path))
            return false;
        if (!isExecutable(path))
            return false;
        return true;
    }

    bool isSupportedExtension(const std::string& extension) {
        std::string ext_lower = extension;
        std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(), ::tolower);

        const std::string supported_extensions[] = {
            ".py", ".pyw",
            ".php",
            ".pl", ".pm",
            ".rb",
            ".sh", ".bash",
            ".js", ".node"
        };

        for (size_t i = 0; i < sizeof(supported_extensions)/sizeof(supported_extensions[0]); i++) {
            if (ext_lower == supported_extensions[i]) {
                return true;
            }
        }

        return false;
    }

    bool isCompatibleInterpreter(const std::string& extension, const std::string& interpreter_path) {
        std::string ext_lower = extension;
        std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(), ::tolower);

        std::string interpreter_lower = interpreter_path;
        std::transform(interpreter_lower.begin(), interpreter_lower.end(), interpreter_lower.begin(), ::tolower);

        std::string interpreter_name = interpreter_lower;
        size_t last_slash = interpreter_lower.find_last_of('/');
        if (last_slash != std::string::npos) {
            interpreter_name = interpreter_lower.substr(last_slash + 1);
        }

        if (ext_lower == ".py" || ext_lower == ".pyw") {
            return (interpreter_name.find("python") != std::string::npos ||
                    interpreter_name == "python" ||
                    interpreter_name == "python2" ||
                    interpreter_name == "python3" ||
                    interpreter_name == "python2.7" ||
                    interpreter_name == "python3.6" ||
                    interpreter_name == "python3.7" ||
                    interpreter_name == "python3.8" ||
                    interpreter_name == "python3.9" ||
                    interpreter_name == "python3.10");
        }
        else if (ext_lower == ".php") {
            return (interpreter_name.find("php") != std::string::npos ||
                    interpreter_name == "php" ||
                    interpreter_name == "php7" ||
                    interpreter_name == "php8" ||
                    interpreter_name == "php-cgi");
        }
        else if (ext_lower == ".pl" || ext_lower == ".pm") {
            return (interpreter_name.find("perl") != std::string::npos ||
                    interpreter_name == "perl");
        }
        else if (ext_lower == ".rb") {
            return (interpreter_name.find("ruby") != std::string::npos ||
                    interpreter_name == "ruby" ||
                    interpreter_name == "ruby2" ||
                    interpreter_name == "ruby3");
        }
        else if (ext_lower == ".sh" || ext_lower == ".bash") {
            return (interpreter_name.find("sh") != std::string::npos ||
                    interpreter_name.find("bash") != std::string::npos ||
                    interpreter_name == "sh" ||
                    interpreter_name == "bash" ||
                    interpreter_name == "dash");
        }
        else if (ext_lower == ".js" || ext_lower == ".node") {
            return (interpreter_name.find("node") != std::string::npos ||
                    interpreter_name == "node" ||
                    interpreter_name == "nodejs");
        }

        std::cerr << "Warning: Unknown CGI extension '" << extension
                  << "' with interpreter '" << interpreter_path
                  << "' - cannot validate compatibility" << std::endl;
        return true;
    }
    std::string getExpectedInterpreter(const std::string& extension) {
        std::string ext_lower = extension;
        std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(), ::tolower);

        if (ext_lower == ".py" || ext_lower == ".pyw") return "python (e.g., /usr/bin/python3)";
        else if (ext_lower == ".php") return "php (e.g., /usr/bin/php)";
        else if (ext_lower == ".pl" || ext_lower == ".pm") return "perl (e.g., /usr/bin/perl)";
        else if (ext_lower == ".rb") return "ruby (e.g., /usr/bin/ruby)";
        else if (ext_lower == ".sh" || ext_lower == ".bash") return "shell (e.g., /bin/bash)";
        else if (ext_lower == ".js" || ext_lower == ".node") return "node.js (e.g., /usr/bin/node)";

        return "appropriate interpreter";
    }
    bool validateRootDirectory(const std::string& root_path, size_t line_num) {
        return validateDirectory(root_path, "root", line_num);
    }

    bool validateIndexFiles(const std::vector<std::string>& index_files,
                           const std::string& root_path, size_t line_num) {
        for (size_t i = 0; i < index_files.size(); i++) {
            std::string full_path = resolvePath(root_path, index_files[i]);
            if (!validateFile(full_path, "index", line_num)) {
                return false;
            }
        }
        return true;
    }

    // bool validateErrorPages(const std::map<int, std::string>& error_pages,
    //                        const std::string& root_path, size_t line_num) {
    //     for (std::map<int, std::string>::const_iterator it = error_pages.begin();
    //          it != error_pages.end(); ++it) {
    //         std::string full_path = resolvePath(root_path, it->second);
    //         if (!validateFile(full_path, "error_page", line_num)) {
    //             std::cerr << "       Error code: " << it->first << std::endl;
    //             return false;
    //         }
    //     }
    //     return true;
    // }

    bool validateUploadDir(const std::string& upload_dir,
                         const std::string& location_root,
                         const std::string& server_root,
                         size_t line_num) {
        if (upload_dir.empty()) {
            return true;
        }

        if (upload_dir[0] == '/') {
            if (directoryExists(upload_dir)) {
                if (isReadable(upload_dir)) {
                    return true;
                } else {
                    std::cerr << "Error: upload_dir directory '" << upload_dir
                              << "' is not readable at line " << line_num + 1 << std::endl;
                    return false;
                }
            } else {
                std::cerr << "Error: upload_dir directory '" << upload_dir
                          << "' does not exist at line " << line_num + 1 << std::endl;
                return false;
            }
        }

        // If upload_dir starts with ./, check it relative to current working directory
        if (upload_dir.find("./") == 0) {
            if (directoryExists(upload_dir)) {
                if (isReadable(upload_dir)) {
                    return true;
                } else {
                    std::cerr << "Error: upload_dir directory '" << upload_dir
                              << "' is not readable at line " << line_num + 1 << std::endl;
                    return false;
                }
            }
        } else {
            std::string full_path_location = resolvePath(location_root, upload_dir);
            if (directoryExists(full_path_location)) {
                if (isReadable(full_path_location)) {
                    return true;
                } else {
                    std::cerr << "Error: upload_dir directory '" << full_path_location
                              << "' is not readable at line " << line_num + 1 << std::endl;
                    return false;
                }
            }

            std::string full_path_server = resolvePath(server_root, upload_dir);
            if (directoryExists(full_path_server)) {
                if (isReadable(full_path_server)) {
                    return true;
                } else {
                    std::cerr << "Error: upload_dir directory '" << full_path_server
                              << "' is not readable at line " << line_num + 1 << std::endl;
                    return false;
                }
            }
        }

        // If neither works, show error
        std::cerr << "Error: upload_dir directory '" << upload_dir
                  << "' does not exist relative to location root '" << location_root
                  << "' or server root '" << server_root
                  << "' at line " << line_num + 1 << std::endl;
        return false;
    }
}

ConfigParser::ConfigParser(const std::string& filename)
            : _filename(filename) {}

ConfigParser::~ConfigParser() {}

bool ConfigParser::parse() {
    if (!readFile())
        return (false);
    return parseContent();
}

bool ConfigParser::readFile() {
    std::ifstream file(_filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file " << _filename << std::endl;
        return false;
    }

    std::string line;
    bool has_content = false;

    while (getline(file, line)) {
        size_t comment_pos = line.find('#');
        if (comment_pos != std::string::npos) {
            line = line.substr(0, comment_pos);
        }

        std::string trimmed_line = trimWhitespace(line);
        _content.push_back(trimmed_line);

        if (!trimmed_line.empty()) {
            has_content = true;
        }
    }
    file.close();

    if (!has_content) {
        std::cerr << "Error: config file " << _filename << " is empty" << std::endl;
        return false;
    }
    return true;
}

std::string ConfigParser::trimWhitespace(const std::string& str) {
    size_t first = str.find_first_not_of(" \n\t\r");
    if (first == std::string::npos)
        return "";
    size_t last = str.find_last_not_of(" \n\t\r");
    return (str.substr(first, last - first + 1));
}

bool ConfigParser::isValidCgiPath(const std::string& path) const {
    if (path.empty() || path[0] != '/') {
        return false;
    }
    if (path.find_first_of(" \t\n\r\"'{};") != std::string::npos) {
        return false;
    }
    return true;
}


bool ConfigParser::hasGarbageAfterSemicolon(const std::vector<std::string>& tokens) const {
    size_t semicolon_pos = 0;
    for (; semicolon_pos < tokens.size(); semicolon_pos++) {
        if (tokens[semicolon_pos] == ";") {
            break;
        }
    }
    return (semicolon_pos != tokens.size() - 1);
}

bool ConfigParser::isDuplicateLocation(const ServerBlock& server, const std::string& path) const {
    const std::vector<LocationBlock>& locations = server.getLocations();
    for (size_t i = 0; i < locations.size(); i++) {
        if (locations[i].getPath() == path) {
            return true;
        }
    }
    return false;
}

bool ConfigParser::hasDuplicatePort(const ServerBlock& server, int port) const {
    const std::vector<int>& ports = server.getPorts();
    for (size_t i = 0; i < ports.size(); i++) {
        if (ports[i] == port) {
            return true;
        }
    }
    return false;
}

bool ConfigParser::hasDuplicateCgiExtension(const LocationBlock& location, const std::string& extension) const {
    const std::map<std::string, std::string>& cgi_extensions = location.getCgiExtensions();
    return cgi_extensions.find(extension) != cgi_extensions.end();
}

std::vector<std::string> ConfigParser::tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    bool in_quotes = false;

    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == '"') {
            in_quotes = !in_quotes;
            token += line[i];
        }
        else if ((line[i] == ' ' || line[i] == '\t') && !in_quotes) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        }
        else if (line[i] == '{' || line[i] == '}') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
            tokens.push_back(std::string(1, line[i]));
        }
        else if (line[i] == ';') {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
            tokens.push_back(std::string(1, line[i]));
        }
        else {
            token += line[i];
        }
    }

    if (!token.empty()) {
        tokens.push_back(token);
    }

    return tokens;
}

bool ConfigParser::parseContent() {
    size_t line_num = 0;
    while (line_num < _content.size()) {
        if (_content[line_num].empty()) {
            line_num++;
            continue;
        }
        std::vector<std::string> tokens = tokenize(_content[line_num]);

        if (tokens.empty()) {
            line_num++;
            continue;
        }

        if (tokens[0] == "server") {
            if (!parseServerBlock(line_num)) {
                return false;
            }
        } else {
            std::cerr << "Error: expected 'server' directive at line " << line_num + 1 << std::endl;
            return false;
        }
    }
    if (_servers.size() > 1) {
        std::cerr << "Error: Only one server block is allowed. Found " << _servers.size() << " server blocks." << std::endl;
        return false;
    }

    for (size_t i = 0; i < _servers.size(); i++) {
        ServerBlock& server = _servers[i];

       if (server.getPorts().empty()) {
            std::cerr << "Error: Server must have at least one 'listen' directive" << std::endl;
            return false;
        }

        if (server.getRoot().empty()) {
            std::cerr << "Error: Server must have a 'root' directive" << std::endl;
            return false;
        }

        if (!exes::validateRootDirectory(server.getRoot(), line_num)) {
            return false;
        }

        if (!exes::validateIndexFiles(server.getIndexFiles(), server.getRoot(), line_num)) {
            return false;
        }

        // if (!exes::validateErrorPages(server.getErrorPages(), server.getRoot(), line_num)) {
        //     return false;
        // }

        server.ensureDefaultErrorPages();

        if (!server.validateErrorPages(line_num)) {
            return false;
        }

        bool hasValidLocation = false;
        const std::vector<LocationBlock>& locations = server.getLocations();
        for (size_t j = 0; j < locations.size(); j++) {
            const std::vector<std::string>& methods = locations[j].getMethods();
            if (!methods.empty()) {
                hasValidLocation = true;

                const LocationBlock& location = locations[j];

                std::string location_root = location.hasRoot() ?
                    location.getRoot() : server.getRoot();

                if (location.hasRoot() && !exes::validateRootDirectory(location_root, line_num)) {
                    return false;
                }

                if (location.hasIndex() && !exes::validateIndexFiles(location.getIndexFiles(), location_root, line_num)) {
                    return false;
                }

                if (!exes::validateUploadDir(location.getUploadDir(), location_root, server.getRoot(), line_num)) {
                    return false;
                }
            }
        }

        if (!hasValidLocation) {
            std::cerr << "Error: Server must have at least one location block with 'allowed_methods'" << std::endl;
            return false;
        }
    }

    return true;
}

bool ConfigParser::isValidLocationPath(const std::string& path) const {
    if (path == ".") {
        return false;
    }
    if (path[0] != '/' && (path.size() < 2 || path[0] != '~')) {
        return false;
    }
    if (path.size() > 1 && path[path.size() - 1] == '/') {
        return false;
    }
    return true;
}


bool ConfigParser::parseServerBlock(size_t& line_num) {
    std::vector<std::string> tokens = tokenize(_content[line_num]);
    if (tokens.size() != 2 || tokens[1] != "{") {
        std::cerr << "Error: Expected a brace '{' after 'server' at line " << line_num + 1 << std::endl;
        return false;
    }

    ServerBlock server;
    line_num++;

    while (line_num < _content.size()) {
        if (_content[line_num].empty()) {
            line_num++;
            continue;
        }
        tokens = tokenize(_content[line_num]);

        if (tokens.empty()) {
            line_num++;
            continue;
        }

        if (tokens[0] == "}") {
            server.applyServerDefaultsToLocations();
            _servers.push_back(server);
            line_num++;
            return true;
        }
        else if (tokens[0] == "listen") {
            if (tokens.size() < 2 || tokens.back() != ";") {
                std::cerr << "Error: Invalid listen directive at line " << line_num + 1 << std::endl;
                return false;
            }

            for (size_t i = 1; i < tokens.size() - 1; i++) {
                std::string listen = tokens[i];
                size_t colon_pos = listen.find(':');

                if (colon_pos != std::string::npos) {



                    // m not sure yet about this part
                    if (server.getHost() == "0.0.0.0" || listen.substr(0, colon_pos) == "localhost" || listen.substr(0, colon_pos) == server.getHost())
                        server.setHost(listen.substr(0, colon_pos));
                    else
                    {
                        std::cerr << "Error: Invalid HOST number '" << listen.substr(0, colon_pos) << " " << server.getHost()
                                  << "' at line " << line_num + 1 << std::endl;
                        return false;
                    }
                    // tell here



                    std::string host_part = listen.substr(0, colon_pos);
                    std::string port_part = listen.substr(colon_pos + 1);

                    if (host_part != "localhost") {
                        bool valid_ip = true;
                        int dot_count = 0;

                        for (size_t j = 0; j < host_part.length(); j++) {
                            if (host_part[j] == '.') {
                                dot_count++;
                            } else if (!std::isdigit(host_part[j])) {
                                valid_ip = false;
                                break;
                            }
                        }

                        if (!valid_ip || dot_count != 3 || host_part[0] == '.' ||
                            host_part[host_part.length() - 1] == '.' ||
                            host_part.find("..") != std::string::npos) {
                            std::cerr << "Error: Invalid IP address ------> '" << host_part
                                      << "' at line " << line_num + 1 << std::endl;
                            return false;
                        }

                        std::istringstream iss(host_part);
                        std::string octet;
                        while (std::getline(iss, octet, '.')) {
                            int num = std::atoi(octet.c_str());
                            if (num < 0 || num > 255) {
                                std::cerr << "Error: Invalid IP octet '" << octet
                                          << "' at line " << line_num + 1 << std::endl;
                                return false;
                            }
                        }
                    }

                    server.setHost(host_part);

                    for (size_t j =0; j < port_part.length(); j++ ) {
                        if (!std::isdigit(port_part[j])) {
                            std::cerr << "Error: Port contain non-degit characters '" << port_part[j]
                                << "'in '" << port_part << "'at line " << line_num + 1 << std::endl;
                            return false;
                        }
                    }
                    int port = std::atoi(port_part.c_str());
                    if (port <= 0 || port > 65535) {
                        std::cerr << "Error: Invalid port number '" << port_part
                                  << "' at line " << line_num + 1 << std::endl;
                        return false;
                    }
                    if (hasDuplicatePort(server, port)) {
                        std::cerr << "Error: Duplicate port " << port
                            << " in listen directive at line " << line_num + 1 << std::endl;
                        return false;
                    }
                    server.addPort(port);
                } else {
                    int port = std::atoi(listen.c_str());
                    if (port <= 0 || port > 65535) {
                        std::cerr << "Error: Invalid port number '" << port
                                  << "' at line " << line_num + 1 << std::endl;
                        return false;
                    }
                    if (hasDuplicatePort(server, port)) {
                        std::cerr << "Error: Duplicate port " << port
                            << " in listen directive at line " << line_num + 1 << std::endl;
                        return false;
                    }
                    server.addPort(port);
                }
            }
        }
        else if (tokens[0] == "server_name") {
            if (tokens.size() < 2 || tokens.back() != ";") {
                std::cerr << "Error: Invalid server_name directive at line " << line_num + 1 << std::endl;
                return false;
            }

            for (size_t i = 1; i < tokens.size() - 1; i++) {
                server.addServerName(tokens[i]);
            }
        }
        else if (tokens[0] == "root") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid root directive at line " << line_num + 1 << std::endl;
                return false;
            }
            server.setRoot(tokens[1]);
        }
        else if (tokens[0] == "index") {
            if (tokens.size() < 2 || tokens.back() != ";") {
                std::cerr << "Error: Invalid index directive at line " << line_num + 1 << std::endl;
                return false;
            }

            for (size_t i = 1; i < tokens.size() - 1; i++) {
                server.addIndexFile(tokens[i]);
            }
        }
        else if (tokens[0] == "error_page") {
            if (tokens.size() != 4 || tokens[3] != ";") {
                std::cerr << "Error: Invalid error_page directive at line " << line_num + 1 << std::endl;
                return false;
            }

            int error_code = std::atoi(tokens[1].c_str());
            if (error_code < 100 || error_code > 599) {
                std::cerr << "Error: Invalid HTTP error code at line " << line_num + 1 << std::endl;
                return false;
            }
            server.addErrorPage(error_code, tokens[2]);
        }
        else if (tokens[0] == "client_max_body_size") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid client_max_body_size directive at line " << line_num + 1 << std::endl;
                return false;
            }

            std::string size_str = tokens[1];
            size_t size = std::atoi(size_str.c_str());
            char unit = size_str.empty() ? ' ' : size_str[size_str.size() - 1];

            if (unit == 'M' || unit == 'm') {
                size *= 1024 * 1024;
            } else if (unit == 'K' || unit == 'k') {
                size *= 1024;
            } else if (!std::isdigit(unit) && unit != ' ') {
                std::cerr << "Error: Invalid unit in client_max_body_size at line " << line_num + 1 << std::endl;
                return false;
            }

            server.setClientMaxBodySize(size);
        }
        else if (tokens[0] == "location") {
            LocationBlock location;
            if (tokens.size() != 3 || tokens[2] != "{") {
                std::cerr << "Error: Invalid listen directive at line " << line_num + 1 << std::endl;
                return false;
            }
            if (!parseLocationBlock(line_num, location)) {
                return false;
            }
            if (isDuplicateLocation(server, location.getPath())) {
            std::cerr << "Error: Duplicate location path '" << location.getPath()
                      << "' at line " << line_num + 1 << std::endl;
            return false;
            }
            server.addLocation(location);
            line_num--;
        }
        else {
            std::cerr << "Error: Unknown directive '" << tokens[0] << "' at line " << line_num + 1 << std::endl;
            return false;
        }

        line_num++;
    }

    std::cerr << "Error: Unexpected end of file while parsing server block" << std::endl;
    return false;
}

bool ConfigParser::parseLocationBlock(size_t& line_num, LocationBlock& location) {
    std::vector<std::string> tokens = tokenize(_content[line_num]);

    if (tokens.size() < 3 || tokens[2] != "{" || !isValidLocationPath(tokens[1])) {
        std::cerr << "Error: Invalid location path " << std::endl;
        return false;
    }

    location.setPath(tokens[1]);
    line_num++;

    while (line_num < _content.size()) {
        if (_content[line_num].empty()) {
            line_num++;
            continue;
        }
        tokens = tokenize(_content[line_num]);

        if (tokens.empty()) {
            line_num++;
            continue;
        }

        if (tokens[0] == "}") {
            line_num++;
            return true;
        }

        if (hasGarbageAfterSemicolon(tokens)) {
            std::cerr << "Error: Extra characters after semicolon at line " << line_num + 1 << std::endl;
            return false;
        }

        if (tokens[0] == "allowed_methods") {
            if (tokens.size() < 2 || tokens.back() != ";") {
                std::cerr << "Error: Invalid allowed_methods directive at line " << line_num + 1 << std::endl;
                return false;
            }

            std::vector<std::string> methods;
            for (size_t i = 1; i < tokens.size() - 1; i++) {
                // Convert method to uppercase for case-insensitive comparison
                std::string method = tokens[i];
                std::transform(method.begin(), method.end(), method.begin(), ::toupper);

                // Check if method is valid
                if (method != "GET" && method != "POST" && method != "DELETE") {
                    std::cerr << "Error: Invalid method '" << tokens[i]
                              << "' at line " << line_num + 1
                              << ". Only GET, POST, and DELETE are allowed." << std::endl;
                    return false;
                }
                methods.push_back(method);
            }
            location.setMethods(methods);
        }
        else if (tokens[0] == "root") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid root directive at line " << line_num + 1 << std::endl;
                return false;
            }
            if (!exes::validateRootDirectory(tokens[1], line_num)) {
                return false;
            }
            location.setRoot(tokens[1]);
            // REMOVE THIS LINE: location.setHasRoot(true);
        }
        else if (tokens[0] == "index") {
            if (tokens.size() < 2 || tokens.back() != ";") {
                std::cerr << "Error: Invalid index directive at line " << line_num + 1 << std::endl;
                return false;
            }

            std::vector<std::string> indexes;
            for (size_t i = 1; i < tokens.size() - 1; i++) {
                indexes.push_back(tokens[i]);
            }
            location.setIndexFiles(indexes);
        }
        else if (tokens[0] == "autoindex") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid autoindex directive at line " << line_num + 1 << std::endl;
                return false;
            }

            if (tokens[1] != "on" && tokens[1] != "off") {
                std::cerr << "Error: autoindex must be 'on' or 'off' at line " << line_num + 1 << std::endl;
                return false;
            }
            location.setAutoindex(tokens[1] == "on");
        }
        else if (tokens[0] == "cgi_extension") {
            if (tokens.size() != 4 || tokens[3] != ";") {
                std::cerr << "Error: Invalid cgi_extension directive at line " << line_num + 1 << std::endl;
                return false;
            }

            if (tokens[1].empty() || tokens[1][0] != '.') {
                std::cerr << "Error: CGI extension must start with '.' at line " << line_num + 1 << std::endl;
                return false;
            }

            if (hasDuplicateCgiExtension(location, tokens[1])) {
                std::cerr << "Error: Duplicate CGI extension '" << tokens[1]
                          << "' at line " << line_num + 1 << std::endl;
                return false;
            }
            if (!exes::isSupportedExtension(tokens[1])) {
                std::cerr << "Error: Unsupported CGI extension '" << tokens[1]
                    << "' at line " << line_num + 1 << std::endl;
                std::cerr << "       Supported extensions: .py, .php, .pl, .rb, .sh, .js, .cgi, etc." << std::endl;
                return false;
            }
            if (!exes::isValidInterpreterPath(tokens[2])) {
                std::cerr << "Error: CGI interpreter path '" << tokens[2]
                    << "' is invalid, does not exist, or is not executable at line "
                    << line_num + 1 << std::endl;
                return false;
            }
            if (!exes::isCompatibleInterpreter(tokens[1], tokens[2])) {
                std::cerr << "Error: CGI extension '" << tokens[1]
                          << "' is not compatible with interpreter '" << tokens[2]
                          << "' at line " << line_num + 1 << std::endl;
                std::cerr << "       Expected: " << exes::getExpectedInterpreter(tokens[1]) << std::endl;
                return false;
            }

            location.addCgiExtension(tokens[1], tokens[2]);
        }
        else if (tokens[0] == "upload_dir") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid upload_dir directive at line " << line_num + 1 << std::endl;
                return false;
            }
            location.setUploadDir(tokens[1]);

        }
        else if (tokens[0] == "client_max_body_size") {
            if (tokens.size() != 3 || tokens[2] != ";") {
                std::cerr << "Error: Invalid client_max_body_size directive at line " << line_num + 1 << std::endl;
                return false;
            }

            std::string size_str = tokens[1];
            size_t size = std::atoi(size_str.c_str());
            char unit = size_str.empty() ? ' ' : size_str[size_str.size() - 1];

            if (unit == 'M' || unit == 'm') {
                size *= 1024 * 1024;
            } else if (unit == 'K' || unit == 'k') {
                size *= 1024;
            }

            location.setClientMaxBodySize(size);
        }
        else if (tokens[0] == "return") {
            if (tokens.size() != 4 || tokens[3] != ";") {  // Should have 4 tokens including semicolon
                std::cerr << "Error: Invalid return directive at line " << line_num + 1 << std::endl;
                return false;
            }

            int code = std::atoi(tokens[1].c_str());
            if (code < 100 || code > 599) {
                std::cerr << "Error: Invalid return code '" << tokens[1]
                          << "' at line " << line_num + 1 << std::endl;
                return false;
            }
            location.setReturnCode(code);
            location.setReturnUrl(tokens[2]);
        }
        else {
            std::cerr << "Error: Unknown location directive '" << tokens[0] << "' at line " << line_num + 1 << std::endl;
            return false;
        }

        line_num++;
    }

    std::cerr << "Error: Unexpected end of file while parsing location block" << std::endl;
    return false;
}
