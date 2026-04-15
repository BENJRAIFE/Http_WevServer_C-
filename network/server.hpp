#ifndef SERVER_HPP
#define SERVER_HPP

#include "../header/class_header.hpp"
#include "ServerBlock.hpp"
#include <map>
#include <vector>
#include <string>

#include <unistd.h>     // for pipe(), fork(), dup2(), close(), read()
#include <sys/wait.h>   // for waitpid()
#include <cstdlib>      // for setenv(), exit()
#include <fcntl.h>
#include "RequestParser.hpp"
#include "../header/helper_function/my_lib.hpp"



typedef struct  
{
    int pip;
    int pid;
    int client;
    std::string out;
    std::string name;
    int  write_fd;
    std::string write_buffer;
    int write_offset;



}cgi_struct;

typedef struct 
{
    int fd_file;
    
} GET_struct;
class Server {
private:
    int epoll;
    int socket_fd;
    std::string ip;
    std::string port;
    struct addrinfo hints;
    struct addrinfo* res;
    ServerBlock data;
    struct epoll_event ev;
    std::vector<int> clients;
   
    // std::map<int, cgi_write> cgi_write;
    std::map<int, GET_struct> GET;
    std::map<int, size_t > POST;
    std::map<int, std::string> chunkedbody;
    std::map<int , bool> is_complete;
    std::map<int, std::string> request;

    std::map<int, std::string> body;           // this bodys for POST medoth 
    std::map<int, RequestParser > parsers;      // just modified to pointer
    std::map<int, std::string> responses;
    
    void processRequest(int client_fd);
    void handleGetRequest(int client_fd, const RequestParser& parser);
    void handlePostRequest(int client_fd, const RequestParser& parser) ;
    void handleDeleteRequest(int client_fd, const RequestParser& parser);
    std::string ChunckedCgi(int client_fd, const RequestParser &parser, const LocationBlock &location);
    void handleFileUpload(int client_fd, const RequestParser& parser,const LocationBlock &location);
    std::string createErrorResponse(int code, const std::string& message);
    
    
    // method : help function 
    int  match_location(std::string);
    std::string listFile(std::string);
    
    //cgi
    int check_cgi_exist(std::string path);
    std::string getCgiInterpreter(const std::string& scriptPath, const LocationBlock& loc);
    std::string executeCGI(const std::string &scripthPath,const RequestParser &parser,const LocationBlock &loc,int client_fd);
    std::string executeCGIGet(const std::string &scripthPath,const RequestParser &parser,const LocationBlock &loc,int client_fd);
    std::string getFileExtension(const std::string &mime_type) ;
    bool isCgiRequest(const std::string& file_path, const LocationBlock& loc) ;
    bool isCgiPost(const std::string& file_path, const LocationBlock& loc) ;
public:

    std::map<int , bool> in_cgi;
     std::map<int, cgi_struct> cgi;
    std::map<int, double> timeout;
    void sendErrorResponse(int client_fd, int code, const std::string& message);
    Server();
    Server(std::string ip, std::string port);
    Server(ServerBlock& data, int index);
    Server(const Server& obj);
    ~Server();



    bool hasCompleteRequest(int client_fd);

    // void handleFileUpload(int client_fd, const RequestParser& parser, const LocationBlock& location);
    void setup();
    std::string trimWhitespace(const std::string& str);
    int setNonBlocking(int fd);
    void addClient(int epoll);
    void set_in_epoll(int epoll);
    void removeClient(int client_fd, int epoll);
    bool client_is_here(int client_fd);
    std::string getIpPort() const;
    int getSocketFD() const;
    void run(struct epoll_event event, int epoll);

    std::string run_cgi(int fd,uint32_t events);
    void write_cgi(int fd, uint32_t events) ;
    bool find_cgi_fd(int fd);
    bool find_cgi_write_fd(int fd);
    void setepoll(int _epoll);
    void handlePostChuncked(int client_fd, const RequestParser &parser,const LocationBlock &location);
    void setPOST(int client_fd, int size);
    size_t getSize(int cient_fd );
    bool is_set(int client);
    // void  handlCunkedUpload(int client_fd, const RequestParser& parser,const LocationBlock &location);
    void cleanup();
    // void send_time_out(int client_fd);
    // void handleGetRequest(int fd);   
    void send_file(int fd);
    bool find_GET_fd(int fd);
    std::string getmemetype_file(const std::string &file_name);
    bool check_cgi_error(pid_t pid , int client_fd);
    void clear_cgi(int fd);
};

#endif