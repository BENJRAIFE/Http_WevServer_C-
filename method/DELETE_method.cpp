#include "../network/server.hpp"
#include "../header/class_header.hpp"
#include "method_headher.hpp"

void Server::handleDeleteRequest(int client_fd, const RequestParser& parser) {

   (void)client_fd;
    (void) parser;
    std::string uri = parser.getPath();
    std::string line = parser.getUri();
    LocationBlock loc = data.getLocations()[match_location(uri)];
    size_t len = loc.getPath().size() == 1 ? 0 : loc.getPath().size() ;
    std::string file_path = loc.getRoot() + uri.substr(len);
    
    // std::cout << "path" << loc.getPath() << std::endl;
    // std::cout << "Root" <<  loc.getRoot() << std::endl;
    // std::cout << "file " << file_path << std::endl;
    e_Status s = status(file_path);
    if (s == _FILE)
    {
        // if (!loc.getCgiExtensions().empty())
        // {
        //     responses[client_fd] = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n<h1> run cgi <h2>";
        // }
        if (!std::remove(file_path.c_str())) {
            sendErrorResponse(client_fd, 204, "Not Found");
        } else {
            sendErrorResponse(client_fd, 404, "Not Found");
        }
    }
    else if (s == _DIR)
    {
        if (line[parser.getPath().size()] != '/' && line != "/")
        {
            sendErrorResponse(client_fd, 409, "Conflict");
            return;
        }
        if (loc.getAutoindex())
        {
            std::string content = listFile( file_path);
            responses[client_fd] = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n" + content;
            return;
        }
        else
        {
            sendErrorResponse(client_fd, 403, "Forbidden");
            return;
        }
        if (loc.getIndexFiles().empty())
        {
            sendErrorResponse(client_fd, 403, "Forbidden");
            return;
        }
        sendErrorResponse(client_fd, 409, "Conflict");
    }
    else
    {
        sendErrorResponse(client_fd, 404, "Not Found");
    }
}

