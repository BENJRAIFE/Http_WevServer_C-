#include "../network/server.hpp"
#include "../header/class_header.hpp"
#include "method_headher.hpp"
#include "../Response/Response.hpp"

std::string getExtension(const std::string& path) {
    size_t pos = path.rfind('.');
    if (pos == std::string::npos)
        return "";
    return path.substr(pos);
}

bool Server ::isCgiPost(const std::string& file_path, const LocationBlock& loc) 
{
    std::string ext = getExtension(file_path);
    std::string interpreter;
    const std::map<std::string, std::string>& cgi_exts = loc.getCgiExtensions();
    std::map<std::string, std::string>::const_iterator it = cgi_exts.find(ext);
    if (it != cgi_exts.end()) 
    {
        interpreter = it->second;
        return true;
    }
    return false;
}

bool Server ::isCgiRequest(const std::string& file_path, const LocationBlock& loc) {
    std::string ext = getExtension(file_path);
    std::string interpreter;
    const std::map<std::string, std::string>& cgi_exts = loc.getCgiExtensions();
    std::map<std::string, std::string>::const_iterator it = cgi_exts.find(ext);
    if (it != cgi_exts.end()) 
    {
        interpreter = it->second;
        return true;
    }
    return false;
}

void Server::send_file(int fd)
{
    GET_struct &get = GET[fd];
    int fd_file = get.fd_file;
    ssize_t nbytes = 10024;
    char BUFFER[nbytes];
    // static ssize_t size  =0;
    ssize_t len =  read(fd_file, BUFFER, nbytes);
    
    if (len < 0)
    {
        // ! error in read file ;
        GET.erase(fd);
        close(fd_file);
        sendErrorResponse(fd, 500, "Internal Server Error");
        return;
    }
    else if (len == 0)
    {
        // * end of file 
        //  std::cout << "send " << size<<" bytes to " << fd << "sokent" << std::endl;
        GET.erase(fd);
        close(fd_file);
        removeClient(fd, epoll);
        return;
    }
    // BUFFER[len] = '\0';
    ssize_t bytes_send = send(fd, BUFFER, len, 0);
    // size += bytes_send;
    if (bytes_send <= 0)
    {
        // * send fun can not send BUFFER or client close connection 
        GET.erase(fd_file);
        close(fd_file);
        removeClient(fd, epoll);
    }

} 
            
void Server::handleGetRequest(int client_fd, const RequestParser& parser) {
    std::string uri = parser.getPath();
    std::string line = parser.getUri();
    LocationBlock loc = data.getLocations()[match_location(uri)];
    size_t len = loc.getPath().size() == 1 ? 0 : loc.getPath().size() ;
    std::string file_path = loc.getRoot() + uri.substr(len);
    // std::cout << loc.getPath()<< std::endl;
    // std::cout << loc.getRoot() << std::endl;
    // std::cout <<"++++" << file_path << std::endl;
    
    e_Status s = status(file_path);
    if (s == _FILE)
    {

        int cgi=isCgiRequest(file_path, loc);
        if (cgi!=0)
        {
            std::string cgi_response= executeCGI(file_path,parser,loc,client_fd);
            return;
        }

        int fd_file = open(file_path.c_str(), O_RDONLY);
        if (fd_file < 0)
        {
            sendErrorResponse(client_fd, 404, "Not Found ");
            return ;
        }
        
        std::string re = "HTTP/1.1 200 OK\r\nContent-Type: " +getmemetype_file(file_path) + "\r\n\r\n";
        send(client_fd, re.c_str(), re.size(), 0);

    
        struct epoll_event ev;
        ev.events = EPOLLOUT ;
        ev.data.fd = client_fd;
        if (epoll_ctl(this->epoll, EPOLL_CTL_MOD, ev.data.fd, &ev) < 0)
            std::cerr << "something happend in epoll after change";
        GET[client_fd].fd_file = fd_file;
        return ;
    }
    else if (s == _DIR)
    {
        if (line[parser.getPath().size()] != '/' && line != "/")
        {
            sendErrorResponse(client_fd, 301, "Moved Permanently");
            return;
        }
        if (loc.getAutoindex())
        {
            std::string content = listFile( file_path);
            responses[client_fd] = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n" + content;
            is_complete[client_fd] = true;

            return;
        }
        if (loc.getIndexFiles().empty())
        {
            sendErrorResponse(client_fd, 403, "Forbidden");
            return;
        }
        file_path += "/" +loc.getIndexFiles()[0];
        //cgi
        std::ifstream file(file_path.c_str());
        if (file.is_open()) {

            // cgi 
            int cgi=isCgiRequest(file_path, loc);
        

            if (cgi!=0)
            {
                std::string cgi_response= executeCGI(file_path,parser,loc,client_fd);
                if(!cgi_response.empty())
                {
                    responses[client_fd]="HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" + cgi_response;
                    is_complete[client_fd] = true;
                    file.clear();
                    return;
                }
            }
            /*
            * ! need to chang it 
            */ 
            std::string content((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
            responses[client_fd] = "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n" + content;
            is_complete[client_fd] = true;
            file.close();
        } else {
            sendErrorResponse(client_fd, 404, "Not Found");
        }
    }
    else
    {
        sendErrorResponse(client_fd, 404, "Not Found");
    }
}