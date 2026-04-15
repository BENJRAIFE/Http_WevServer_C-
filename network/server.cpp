#include "server.hpp"
#include "RequestParser.hpp"
// #include "../method/methods.cpp"
#include <sys/stat.h>
#include "../Response/Response.hpp"
#include <fstream>
#include <sstream>
#include <cstdlib>


Server::Server() : socket_fd(-1), ip("127.0.0.1"), port("8080"), res(NULL) {}

Server::Server(ServerBlock& data, int index) :
    socket_fd(-1), ip(data.getHost()), port(to_string(data.getPorts()[index])), res(NULL), data(data) {
    }

Server::Server(const Server& obj) :
    socket_fd(-1), ip(obj.ip), port(obj.port), res(NULL), data(obj.data) {}

Server::~Server() {
    for (size_t i = 0; i < clients.size(); i++) {
        close(clients[i]);
    }
    if (res) {
        freeaddrinfo(res);
        res = NULL;
    }
    if (socket_fd >= 0) {
        close(socket_fd);
        socket_fd = -1;
    }
}


void Server::cleanup() {
    for (size_t i = 0; i < clients.size(); i++) {
        if (clients[i] >= 0) {
            close(clients[i]);
        }
    }
    clients.clear();
    request.clear();
    parsers.clear();
    responses.clear();

    if (socket_fd >= 0) {
        close(socket_fd);
        socket_fd = -1;
    }
}

int Server::setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void Server::setup() {
    std::memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;
    if (getaddrinfo(ip.c_str(), port.c_str(), &hints, &res)) {
        throw std::runtime_error("getaddrinfo error");
    }
    socket_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (socket_fd < 0) {
        throw std::runtime_error("socket creation error");
    }
    int opt = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        throw std::runtime_error("setsockopt error");
    }
    if (bind(socket_fd, res->ai_addr, res->ai_addrlen)< 0) {
        throw std::runtime_error("bind error");
    }
    if (setNonBlocking(socket_fd)) {
        throw std::runtime_error("fcntl error");
    }
    if (listen(socket_fd, SOMAXCONN) < 0) {
        throw std::runtime_error("listen error");
    }
    std::cout << "start server on " <<  ip << ':' << port << std::endl;
    ev.data.fd = socket_fd;
    ev.events = EPOLLIN;
}

void Server::set_in_epoll(int epoll_fd) {
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, socket_fd, &ev) < 0) {
        std::string msg = "Cannot add server " + getIpPort() + " to epoll: ";
        msg += strerror(errno);
        throw std::runtime_error(msg);
    }
}

void Server::addClient(int epoll_fd) {
    struct sockaddr client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(socket_fd, &client_addr, &client_len);

    if (client_fd < 0) {
        throw std::runtime_error("accept error");
    }

    if (setNonBlocking(client_fd)) {
        close(client_fd);
        throw std::runtime_error("fcntl error");
    }

    struct epoll_event client_ev;
    client_ev.events = EPOLLIN ;
    client_ev.data.fd = client_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_ev) < 0) {
        close(client_fd);
        throw std::runtime_error("epoll_ctl error");
    }

    clients.push_back(client_fd);
    request[client_fd] = "";
    body[client_fd] = "";
    is_complete[client_fd]= false;
    in_cgi[client_fd] =false;

}

void Server::removeClient(int client_fd, int epoll_fd) {
    if (!client_is_here(client_fd)) return;

    clients.erase(std::remove(clients.begin(), clients.end(), client_fd), clients.end());
    request.erase(client_fd);
    parsers.erase(client_fd);
    body.erase(client_fd);
    is_complete.erase(client_fd);
    POST.erase(client_fd);
    responses.erase(client_fd);
    in_cgi.erase(client_fd);
    chunkedbody.erase(client_fd);
    if (epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, NULL) < 0) {
        perror("epoll_ctl del");
    }
    close(client_fd);

}

bool Server::client_is_here(int client_fd) {
    return std::find(clients.begin(), clients.end(), client_fd) != clients.end();
}

// Add this method to check if we have complete request
bool Server::hasCompleteRequest(int client_fd) {
    if (parsers.find(client_fd) == parsers.end()) return false;

    RequestParser& parser = parsers[client_fd];

    if (!parser.isComplete()) return false;

    if (parser.getMethod() == "POST" && parser.hasHeader("content-length")) {
        size_t headers_end = request[client_fd].find("\r\n\r\n") + 4;
        size_t body_size = request[client_fd].size() - headers_end;
        return body_size >= parser.getContentLength();
    }

    return true;
}

void Server::run(struct epoll_event event, int epoll_fd) {
    int client_fd = event.data.fd;
    if (in_cgi[client_fd])
        return;


    if (event.events == EPOLLIN) {

        char buffer[10024];
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);


        if (bytes_read < 0) {
            removeClient(client_fd, epoll_fd);
            return;
        }

        if (bytes_read == 0) {
            removeClient(client_fd, epoll_fd);
            return;
        }

        // Append to request buffer
        request[client_fd].append(buffer, bytes_read);

        if (is_set(client_fd))//check the map of map POST if exist

        {
            body[client_fd].append(buffer, bytes_read);
            processRequest(client_fd);
            if (is_complete[client_fd])
            {
                struct epoll_event ev;
                ev.events = EPOLLOUT ;
                ev.data.fd = client_fd;
                if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, ev.data.fd, &ev) < 0)
                    std::cerr << "something happend in epoll after change";
            }
            return;
        }

        if (parsers.find(client_fd) == parsers.end()) {
            parsers[client_fd] = RequestParser();
        }
        if (request[client_fd].find("\r\n\r\n") != std::string::npos)
        {
            size_t len = request[client_fd].find("\r\n\r\n") + 4;
            body[client_fd] = request[client_fd].substr(len);
            RequestParser& parser = parsers[client_fd];
            if (parser.parse(request[client_fd])) {

                if (parser.isValid()) {
                    POST[client_fd] = 0; //how u read from body (length readed)
                    processRequest(client_fd);
                    if (is_complete[client_fd])
                    {
                        struct epoll_event ev;
                        ev.events = EPOLLOUT ;
                        ev.data.fd = client_fd;
                        if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, ev.data.fd, &ev) < 0)
                            std::cerr << "something happend in epoll after change";

                    }
                } else {
                    sendErrorResponse(client_fd, 400, "Bad Request");
                    is_complete[client_fd] = true;
                    struct epoll_event ev;
                    ev.events = EPOLLOUT ;
                    ev.data.fd = client_fd;
                    if (epoll_ctl(epoll_fd, EPOLL_CTL_MOD, ev.data.fd, &ev) < 0)
                        std::cerr << "something happend in epoll after change";

                }
            }
        }

    }
    else if (event.events == EPOLLOUT ) {

        if (responses.find(client_fd) != responses.end()) {
            std::string& response = responses[client_fd];
            ssize_t bytes_sent = send(client_fd, response.c_str(), response.size(), 0);

            if (bytes_sent > 0) {
                response.erase(0, bytes_sent);
                if (response.empty()) {
                    removeClient(client_fd, epoll_fd);
                }
            } else {
                removeClient(client_fd, epoll_fd);
            }
        } else {

            sendErrorResponse(client_fd, 500, "Internal Server Error");
        }
    } else {
        removeClient(client_fd, epoll_fd);
    }
}

std::string handleRequest(const std::string &redirection, int status) {
    std::string response =
        "HTTP/1.0 " + to_string(status) + " Moved Permanently\r\n"
        "Location: " + redirection + "\r\n"
        "Content-Type: text/html\r\n\r\n"
        "<html><body>Moved to <a href=\"" + redirection  +"\">" + redirection + " </a></body></html>";
    return response;
}

bool find_(std::vector<std::string> methods, const std::string m)
{
    for (size_t i = 0 ; i < methods.size() ; i++)
    {
        if (methods[i] == m)
        {
            return false;
        }
    }
    return true;
}



void Server::processRequest(int client_fd) {
    RequestParser& parser = parsers[client_fd];
    std::string response;
    int index = match_location(parser.getUri());


    const std::map<std::string, std::string>& cookies = parser.getCookies();
    if (!cookies.empty()) {
        for (std::map<std::string, std::string>::const_iterator it = cookies.begin();
             it != cookies.end(); ++it) {
        }
    }


    if (index != -1)
    {
        LocationBlock lo = this->data.getLocations()[index];
        if (!lo.getReturnUrl().empty())
        {
            responses[client_fd] = handleRequest(lo.getReturnUrl(), lo.getReturnCode());
            is_complete[client_fd] = true;
            return;
        }
        if (find_(lo.getMethods(), parser.getMethod()))
        {
            sendErrorResponse(client_fd,405, "Method Not Allowed");
            return;
        }
        
        if (parser.getMethod() == "GET" ) {
            handleGetRequest(client_fd, parser);
        } else if (parser.getMethod() == "POST"  ) {
            if ((to_size_t(parser.getHeader("Content-Length")) <= lo.getClientMaxBodySize()|| 
                parser.getHeader("Transfer-Encoding") == "chunked"))
                handlePostRequest(client_fd, parser);
            else
            {
                sendErrorResponse(client_fd,413, "Payload Too Large");
            }
        } else if (parser.getMethod() == "DELETE" ) {
            handleDeleteRequest(client_fd, parser);
        } else {

            sendErrorResponse(client_fd,405, "Method Not Allowed");


        }
    }
    else
    {
        sendErrorResponse(client_fd,404, "Not Found");
    }

}



std::string Server::createErrorResponse(int code, const std::string& message) {
  (void) message;
    Response res(code);
    return res.get_response(this->data);
}

void free_TCP_BUFFER(int client_fd)
{
    char buffer[100024];
    ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    while (bytes_read <= 0)
    {
        bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    }
    
}
void Server::sendErrorResponse(int client_fd, int code, const std::string& message) {
    responses[client_fd] = createErrorResponse(code, message);
    is_complete[client_fd] = true;

}

std::string Server::getIpPort() const {
    return ip + ":" + port;
}

int Server::getSocketFD() const {
    return socket_fd;
}

bool Server::find_cgi_fd(int fd)
{
    return (cgi.find(fd) != cgi.end());
}
bool Server::find_cgi_write_fd(int fd)
{
    std::map<int, cgi_struct>::iterator it = cgi.begin();
    for (; it != cgi.end(); ++it) {
        if (it->second.write_fd == fd) {
            return true;
        }
    }
    return false;
}


bool Server::find_GET_fd(int fd)
{
    return (GET.find(fd) != GET.end());
}
void Server::setepoll(int _epoll)
{
    epoll = _epoll;
}

void Server::setPOST(int client, int size)
{
    POST[client] = size;
}
size_t Server::getSize(int client)
{
    std::map<int, size_t>::const_iterator it = POST.find(client);
    if (it == POST.end())
        return -1;
    return POST[client];
}
bool Server::is_set(int client)
{
    std::map<int, size_t>::const_iterator it = POST.find(client);
    if (it != POST.end())
        return true;

    return false;
}

std::string Server::getFileExtension(const std::string &mime_type)
{
    if (mime_type == "text/html") return ".html";
    if (mime_type == "text/css") return ".css";
    if (mime_type == "application/json") return ".json";
    if (mime_type == "application/javascript") return ".js";
    if (mime_type == "image/png") return ".png";
    if (mime_type == "image/jpeg") return ".jpg";
    if (mime_type == "application/pdf") return ".pdf";
    if (mime_type == "text/x-python") return ".py";
    if (mime_type == "application/x-perl") return ".pl";
    if (mime_type == "application/x-httpd-php") return ".php";
    if (mime_type == "text/plain") return ".txt";
    return ".txt"; // unknown

}
std::string Server::getmemetype_file(const std::string &file_name)
{

    // extract extension from path
    size_t pos = file_name.rfind('.');
    if (pos == std::string::npos)
        return "";
    std::string ext = file_name.substr(pos);
    if (ext == ".html") return "text/html";
    if (ext == ".css") return "text/css";
    if (ext == ".json") return "application/json";
    if (ext == ".js") return "application/javascript";
    if (ext == ".png") return "image/png";
    if (ext == ".jpg") return "image/jpeg";
    if (ext == ".jpeg") return "image/jpeg";
    if (ext == ".pdf") return "application/pdf";
    if (ext == ".py") return "text/x-python";
    if (ext == ".pl") return "application/x-perl";
    if (ext == ".php") return "application/x-httpd-php";
    if (ext == ".txt") return "text/plain";
    if (ext == ".mp4") return "video/mp4";
    if (ext == ".mp3") return "audio/mpeg";
    return "text/html"; // unknown

}
