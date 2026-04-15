#include "../network/server.hpp"
#include "../header/class_header.hpp"
#include "../network/RequestParser.hpp"
#include "../network/server.hpp"

// #include "server.hpp"


char **buildCgiEnv(const std::map<std::string, std::string> &map, 
                   const std::string &method,
                   const std::string &scriptPath,
                   const std::string &queryString, const RequestParser& parser,
                const std::string body) 
{
    std::vector<std::string> envStrings;


    envStrings.push_back("REQUEST_METHOD=" + method);
    envStrings.push_back("SCRIPT_NAME=" + scriptPath);
    envStrings.push_back("QUERY_STRING=" + queryString);
   
    if (map.find("CONTENT_LENGTH") != map.end())
        envStrings.push_back("CONTENT_LENGTH=" + map.at("CONTENT_LENGTH"));
    else if (parser.getHeader("Transfer-Encoding") == "chunked")
        envStrings.push_back("CONTENT_LENGTH=" + to_string(body.size()));
    if (map.find("CONTENT_TYPE") != map.end())
        envStrings.push_back("CONTENT_TYPE=" + map.at("CONTENT_TYPE"));
    if (map.find("SERVER_PROTOCOL") != map.end())
        envStrings.push_back("SERVER_PROTOCOL=" + map.at("SERVER_PROTOCOL"));
    if (map.find("PATH_INFO") != map.end())
        envStrings.push_back("PATH_INFO=" + map.at("PATH_INFO"));
    if (map.find("PATH_TRANSLATED") != map.end())
        envStrings.push_back("PATH_TRANSLATED=" + map.at("PATH_TRANSLATED"));


    std::map<std::string, std::string>::const_iterator it;
    for (it = parser.getCookies().begin(); it != parser.getCookies().end(); ++it) {
        std::string envVar = "COOKIE_" + it->first + "=" + it->second;
        envStrings.push_back(envVar);
    }

    
    char **envp = new char*[envStrings.size() + 1];
    for (size_t i = 0; i < envStrings.size(); i++) {
        envp[i] = strdup(envStrings[i].c_str()); // copy string to heap
    }
    envp[envStrings.size()] = NULL; 
    
    return envp;
}

std::string Server::getCgiInterpreter(const std::string& scriptPath, const LocationBlock& loc)
{
    const std::map<std::string, std::string>& exts = loc.getCgiExtensions();

    // extract extension from path
    size_t pos = scriptPath.rfind('.');
    if (pos == std::string::npos)
        return "";

    std::string ext = scriptPath.substr(pos); //  ".py"

    // lookup interpreter in the map
    std::map<std::string, std::string>::const_iterator it = exts.find(ext);
    if (it != exts.end())
        return it->second; // "/usr/bin/python3 "

    return ""; 
}

void Server::write_cgi(int fd, uint32_t events) 
{
    //  matching CGI struct
    cgi_struct *data = NULL;
    
    for (std::map<int, cgi_struct>::iterator it = cgi.begin(); it != cgi.end(); ++it) {
        if (it->second.write_fd == fd) {
            data = &it->second;
            break;
        }

    }
    if (!data) return;
    if(check_cgi_error(data->pid, data->client))
    {
        struct epoll_event CGI_ev;
        CGI_ev.events = EPOLLOUT ;
        CGI_ev.data.fd = data->client;
        if (epoll_ctl(this->epoll , EPOLL_CTL_MOD, CGI_ev.data.fd, &CGI_ev) < 0)
            std::cerr << "something happend in epoll after change"; 
        epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
        in_cgi[data->client] = false;
        cgi.erase(fd);
        timeout.erase(fd);
        close(fd);
        epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
        close(fd);
    }
    if (events & EPOLLOUT) {
        size_t remaining = data->write_buffer.size() - data->write_offset;
        if (remaining > 0) {
            ssize_t n = write(fd, data->write_buffer.data() + data->write_offset, remaining);
            if (n >= 0) {
                data->write_offset += n;
            }
   
        }
        if ((size_t)data->write_offset == data->write_buffer.size()) {
         
            epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
            close(fd);
            data->write_fd = -1;
            
        }
    }
}

void Server::clear_cgi(int fd)
{
    cgi_struct &data = this->cgi[fd];
    kill(data.pid, SIGKILL);
    struct epoll_event CGI_ev;
    CGI_ev.events = EPOLLOUT ;
    CGI_ev.data.fd = data.client;
    if (epoll_ctl(this->epoll , EPOLL_CTL_MOD, CGI_ev.data.fd, &CGI_ev) < 0)
        std::cerr << "something happend in epoll after change"; 
    epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
    in_cgi[data.client] = false;
    cgi.erase(fd);
    timeout.erase(fd);
    close(fd);
    epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
    close(fd);
}

std::string  Server::run_cgi(int fd,uint32_t events)
{
    //post ------
    (void)events;
    cgi_struct &data = this->cgi[fd];
    // RequestParser &parser =parsers[data.client];
    if(check_cgi_error(data.pid, data.client))
    {
        clear_cgi(fd);
        return "";
    }
   
    char buffer[4069];
    ssize_t bytesRead;
    //read cgi outut
    double time = TIME_OUT;
    double now  = ft_time() - timeout[fd];
    if (now > time)
    {
        int client= data.client;
        clear_cgi(fd);
        sendErrorResponse(client, 504, "");
        return "";
    }

    bytesRead = read(fd,buffer, 4069 - 1);
    if (bytesRead < 0)
        return "";
    buffer[bytesRead] = '\0';
    data.out += buffer;
    if ( bytesRead > 0)
        return "";
   
    responses[data.client]=   data.out ;
    //need to change the response 
    is_complete[data.client]= true;
  
    struct epoll_event CGI_ev;
    CGI_ev.events = EPOLLOUT ;
    CGI_ev.data.fd = data.client;
    if (epoll_ctl(this->epoll , EPOLL_CTL_MOD, CGI_ev.data.fd, &CGI_ev) < 0)
        std::cerr << "something happend in epoll after change"; 
    epoll_ctl(this->epoll, EPOLL_CTL_DEL, fd, NULL);
    in_cgi[data.client] = false;
    cgi.erase(fd);
    timeout.erase(fd);
    close(fd);
    // out.close();
    // run()
    return  "ok";
}

std::string getCurrentTime() {
    time_t now = time(0);
    struct tm *gmt = gmtime(&now);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S GMT", gmt);
    return std::string(buffer);
}

bool Server::check_cgi_error(pid_t pid , int client_fd)
{
    int status = 0;
    pid_t ret = waitpid(pid, &status, WNOHANG);
    if (ret > 0 ) {
        // Child finished.  Check how it ended.
        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            if (code != 0) {
                // Script exited with an error code.
                sendErrorResponse(client_fd, 500, "");
                return true;
            }
            // Script exited cleanly (code 0): OK.
        }
        else if (WIFSIGNALED(status)) {
            // Script was killed by a signal (timeout, segfault, etc.)
            sendErrorResponse(client_fd, 500, "");
            return true;
        }
        
    }
    else if (ret == -1){
        // ret < 0: an error in waitpid itself.
        sendErrorResponse(client_fd, 500, "");
        return true;
    }
    return false;
}
std::string Server::executeCGI(const std::string& scriptPath, 
                              const RequestParser& parser, 
                              const LocationBlock& loc,int client_fd) {
    
    
    int pipefd[2];

                                
    int inpipe[2];
    if(pipe(pipefd) == -1 || pipe(inpipe)==-1)
    {
        sendErrorResponse(client_fd, 404, "Not Found");
        return "";
    }
    

    pid_t pid = fork();
    std::string interpreter = getCgiInterpreter(scriptPath,loc);
    std::string body;
    std::string te = parser.getHeader("Transfer-Encoding");
    std::transform(te.begin(), te.end(), te.begin(), ::tolower);
    if (te == "chunked") {
            body = chunkedbody[client_fd];
            std::ostringstream oss;
            oss << body.size();
        }
    else
        body= this->body[client_fd];
    if (pid == 0) {    
        
        if(access(scriptPath.c_str(),X_OK)!=0)
        {
        sendErrorResponse(client_fd, 504, "");//change error status
            
        }
        // close read end, keep write end
        close(inpipe[1]);
        close(pipefd[0]);
        
        dup2(inpipe[0],STDIN_FILENO);
        dup2(pipefd[1], STDOUT_FILENO); // redirect stdout to pipe write end
        
        // dup2(open("/dev/null",O_RDWR),STDERR_FILENO);
        close(pipefd[1]);  // close pipfd after dup2
        close(inpipe[0]);
        
        char *argv[] = {
            const_cast<char *>(interpreter.c_str()),
            const_cast<char *>(scriptPath.c_str()),
            NULL
        };
        std::map<std::string, std::string> cgiMap = parser.getCgiEnvironment();
        
        char **envp = buildCgiEnv(cgiMap, parser.getMethod(), scriptPath, parser.getQueryString(),parser,body);
        
        // freeEnv(envp);
        if(!interpreter.empty())//need to know why i add this 
        {
            execve(interpreter.c_str(), argv, envp);
        }
        //need if execve failed to sentError response
        std::exit(1);  
    }
    else if (pid > 0) {
        //-----------------------------
       
        close(pipefd[1]);//close write end;
        close(inpipe[0]);
     
     
             // make both fds non-blocking
        int flags;
        flags = fcntl(pipefd[0], F_GETFL, 0);
        if (flags != -1) fcntl(pipefd[0], F_SETFL, flags | O_NONBLOCK);
        flags = fcntl(inpipe[1], F_GETFL, 0);
        if (flags != -1) fcntl(inpipe[1], F_SETFL, flags | O_NONBLOCK);
        
        cgi[pipefd[0]].pid    = pid;
        cgi[pipefd[0]].pip    = pipefd[0];
        cgi[pipefd[0]].client = client_fd;
        cgi[pipefd[0]].out ="";
        cgi[pipefd[0]].name=scriptPath;
        
        cgi[pipefd[0]].write_fd = -1;
        cgi[pipefd[0]].write_buffer = body;
        cgi[pipefd[0]].write_offset = 0;
        struct epoll_event ev;
        ev.events = EPOLLIN ;    
        ev.data.fd = pipefd[0];
        epoll_ctl(this->epoll, EPOLL_CTL_ADD, pipefd[0], &ev);
        
        if(!body.empty())
        {
            cgi[pipefd[0]].write_fd = inpipe[1];
            struct epoll_event evw;
            evw.events = EPOLLOUT ;
            evw.data.fd = inpipe[1];
            epoll_ctl(this->epoll, EPOLL_CTL_ADD, inpipe[1], &evw);
            // write(inpipe[1],body.c_str(),body.size());
        }
        else
        {
            close(inpipe[1]);
        }
        timeout[pipefd[0]] = ft_time();
        in_cgi[client_fd] = true;
    }
    else
    {
        close(pipefd[0]);
        close(pipefd[1]);
        close(inpipe[0]);
        close(inpipe[1]);

        return "";
    }
    return "";
}
