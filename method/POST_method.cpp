#include "../network/server.hpp"
#include "../header/class_header.hpp"
#include "../Response/Response.hpp"
#include "../header/helper_function/my_lib.hpp"
#include "method_headher.hpp"
#include <fstream>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdlib>  // for rand, srand
#include <ctime>    // for time

std::string getExtensionFromPath(const std::string& path) {
    size_t dot_pos = path.rfind('.');
    size_t slash_pos = path.rfind('/');

    if (dot_pos != std::string::npos && dot_pos > slash_pos) {
        return path.substr(dot_pos);
    }
    return ""; // extetion not found 
}


std::string generateRandomName(int length , int client) {
    (void) client;
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const int maxIndex = sizeof(charset) - 1;
    std::string result;
    result.reserve(length);

    for (int i = 0; i < length; i++) {
        result += charset[rand() % maxIndex];
    }
    return result;
}

void Server::handleFileUpload(int client_fd, const RequestParser& parser,const LocationBlock &location) 
{
    // (void)location;
    static std::map<int, std::string> _dist;

    // size_t len = getSize(client_fd) ;
    std::string &_body = body[client_fd];
 
    std::string dest;
    std::string file_extention = getFileExtension(parser.getContentType());
    if (_dist.find(client_fd) == _dist.end())
    {
        dest = location.getUploadDir()+"/"+ generateRandomName(10 , client_fd)  + file_extention;//this is for generating random names
        _dist[client_fd] = dest;
    }
    else
        dest = _dist[client_fd];
    //write in the file
    std::ofstream out(dest.c_str(),std::ios::out | std::ios::app);
    if (!out.is_open())
    {
        sendErrorResponse(client_fd, 401, "can not open file");
        return ;
    }
    std::string size = parser.getHeader("Content-Length");

    if (getSize(client_fd) + _body.size() >= to_size_t(size))
    {
        size_t readlen = getSize(client_fd);
        readlen = to_size_t(size) - readlen;

        out.write(_body.c_str(), readlen);
        setPOST(client_fd, getSize(client_fd) + readlen);
    }
    else
    {
        out.write(_body.c_str(), _body.size());
          
        setPOST(client_fd, getSize(client_fd) + _body.size());
    }
    
    _body = "";
    body[client_fd] = "";
    static int i;
    
    if (getSize(client_fd) >= to_size_t(size))
    {
        i = 0;
        _dist.erase(client_fd);
        sendErrorResponse(client_fd, 201, "create");  
    }
    out.close();  
}

void Server::handlePostChuncked(int client_fd, const RequestParser &parser,const LocationBlock &location)
{
    (void)parser;
    static std::map<int, std::string> _dist;
    std::string &_body = body[client_fd];
    std::string dest;
    std::string file_extention = getFileExtension(parser.getContentType());
    if (_dist.find(client_fd) == _dist.end())
    {
        dest = location.getUploadDir()+"/"+ generateRandomName(10 , client_fd)  + file_extention;
        _dist[client_fd] = dest;
    }
    else
        dest = _dist[client_fd];
    //write in the file

    std::string buffer;
    size_t chunk_size=0;
     size_t pos = 0;
    while(pos < _body.size())
    {
            size_t line_size =  _body.find("\r\n");
            std::string line ;
            if (line_size == std::string::npos)
            {
                sendErrorResponse(client_fd, 201, "create");
                return;
            }
            else
                line = _body.substr(0, line_size);
            std::istringstream iss(line);
            
            iss >> std::hex >> chunk_size;
            if (!chunk_size)
                break;
            if(_body.size()< chunk_size +2)
            {
                break;
            }
            _body=_body.substr(line_size+2);
            std::string chunck_data=_body.substr(0,chunk_size);

            buffer += _body.substr(0, chunk_size);
            _body = _body.substr(chunk_size + 2);
        }
        std::ofstream out(dest.c_str(),  std::ios::out| std::ios::app);

        if (!out.is_open())
        {
            sendErrorResponse(client_fd, 401, "can not open file");
            return ;
        }
        out.write(buffer.c_str(), buffer.size());
  
       
        out.close();
        if (chunk_size == 0)
        {
            _dist.erase(client_fd);
            body.erase(client_fd);
            sendErrorResponse(client_fd, 201, "create");
        }
}



std::string Server::ChunckedCgi(int client_fd, const RequestParser &parser, const LocationBlock &location) {
    (void)parser;
    (void)location;
    
    std::string &_body = body[client_fd];
    std::string buffer;  // accumulate ALL data
    size_t chunk_size = 0;
    
    
    // process ALL chunks in the buffer (like handlePostChuncked does)
    while (true) {
        // find chunk size line (from the beginning each time, like  working version)
        size_t line_size = _body.find("\r\n");
        if (line_size == std::string::npos) {
            break;
        }
        
        std::string line = _body.substr(0, line_size);        
        std::istringstream iss(line);
        iss >> std::hex >> chunk_size;
        
        // remove the chunk size line + CRLF
        _body = _body.substr(line_size + 2);
        
        if (!chunk_size) {
            is_complete[client_fd] = true;
            break;
        }
        
        // check if we have enough data for this chunk + \r\n
        if (_body.size() < chunk_size + 2) {
           // put the chunk size line back since we can't process this chunk yet
            _body = line + "\r\n" + _body;
            break;
        }
        
        // extract chunk data
        std::string chunk_data = _body.substr(0, chunk_size);
        buffer += chunk_data;  // accumulate like your working version
        
        // remove chunk data + trailing CRLF
        _body = _body.substr(chunk_size + 2);
        
    }
    
    
    return buffer;
}

void Server::handlePostRequest(int client_fd, const RequestParser &parser)
{

    int location_index = match_location(parser.getUri());

    const LocationBlock& location = data.getLocations()[location_index];

    
    size_t len = parser.getHeader("Content-Type").find(";");
   
    if (parser.getHeader("Transfer-Encoding") == "chunked") {

            std::string uri = parser.getPath();   // "/images/index.py"
            std::string loc = location.getPath(); // "/images"

            
            if (uri.size() != 1 && loc.length() != 1) 
                uri = uri.substr(loc.length()); // "/index.py"

            std::string scriptPath = location.getRoot() + uri;
            int cgi=isCgiRequest(scriptPath, location);
            if (location.getCgiExtensions().empty() || cgi == 0)
                handlePostChuncked(client_fd,parser,location);
            else
            {
                chunkedbody[client_fd].append(ChunckedCgi(client_fd,parser,location)) ;
                if (is_complete[client_fd])
                {
                    executeCGI(scriptPath,parser,location,client_fd);
                }
                
            if (!is_complete[client_fd] && body[client_fd].size() > 0) {
                // Check if it ends with final chunk marker
                std::string remaining = body[client_fd];
              
            }

            if (is_complete[client_fd]) {
                executeCGI(scriptPath,parser,location,client_fd);
            }
            }
  
    }
    else if (parser.getHeader("Content-Type").substr(0, len) == "application/x-www-form-urlencoded" ) {

           std::string uri = parser.getPath();   // "/images/index.py"
           std::string loc = location.getPath(); // "/images"
           
           if (uri.size() != 1 && loc.length() != 1) 
               uri = uri.substr(loc.length()); // "/index.py"
           
           std::string scriptPath = location.getRoot() + uri;
           int cgi=isCgiRequest(scriptPath, location);
           if (location.getCgiExtensions().empty() || cgi == 0)
           {
               handleFileUpload(client_fd,  parser, location);
            }
            else 
            {
                setPOST(client_fd, this->body[client_fd].size());
                if (getSize(client_fd) >= to_size_t(parser.getHeader("Content-Length")))
                        executeCGI(scriptPath, parser, location, client_fd);
            }
              
       
   } 
    else if (!parser.getHeader("Content-Length").empty()) {

            std::string uri = parser.getPath();   // "/images/index.py"
           std::string loc = location.getPath(); // "/images"
          
           if (uri.size() != 1 && loc.length() != 1) 
               uri = uri.substr(loc.length()); // "/index.py"
           
           std::string scriptPath = location.getRoot() + uri;
           int cgi=isCgiRequest(scriptPath, location);
           if (location.getCgiExtensions().empty() || cgi == 0)
            {
                handleFileUpload(client_fd,  parser, location);  
            }
            else

            {
                setPOST(client_fd, this->body[client_fd].size());
                if (getSize(client_fd) >= to_size_t(parser.getHeader("Content-Length")))
                    executeCGI(scriptPath, parser, location, client_fd);
            }
                
    }
    else 
        sendErrorResponse(client_fd, 400, "Bad Request");
}


std::string Server::trimWhitespace(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}