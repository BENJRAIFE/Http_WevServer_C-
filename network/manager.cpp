#include "manager.hpp"
#include "../header/class_header.hpp"
Manager::Manager(std::vector<ServerBlock> ser_)
   : data(ser_)
{

}

void Manager::start_server()
{
  
  std::vector<int> PORT = data[0].getPorts();
  for (int i = 0; i < (int)PORT.size(); i++)
  {
    servers.push_back(Server(data[0] , i));
  }
  for (int i = 0; i < (int)servers.size(); i++)
  {
      try{
          servers[i].setup();
      }catch(std::exception& e)
      {
        std::cerr <<  e.what() << std::endl;
        servers.erase(servers.begin()+ i);
        i--;
      }
  }
}

void Manager::add_all_servers_to_epoll()
{
  for(int i = 0; i < (int)servers.size(); i++)
  {
    try
    {
      servers[i].set_in_epoll(this->epoll);
      servers[i].setepoll(this->epoll);
    }catch(std::exception& e)
    {
      std::cerr <<  e.what() << std::endl;
      servers.erase(servers.begin() + i);
      data.erase(data.begin() + i);
      i--;
    }
  }
}

t_noName Manager::server_or_client(int fd)
{
  t_noName ok;
    ok.flag = NON;
    ok.index = -1;
  for (int i = 0;i < (int)servers.size(); i++)
  {
    if (servers[i].getSocketFD() == fd)
    {
      ok.flag = SERVER;
      ok.index = i;
      return ok;
    }
    if (servers[i].find_GET_fd(fd))
    {
      ok.flag = GET;
      ok.index = i;
      return ok;
    }
    if (servers[i].client_is_here(fd))
    {
      ok.flag = CLIENT;
      ok.index = i;
      return ok;
    }
    if (servers[i].find_cgi_fd(fd))
    {
      ok.flag = CGI;
      ok.index = i;
      return ok;
    }
    if (servers[i].find_cgi_write_fd(fd))
    {
      ok.flag = CGI_WRITE;
      ok.index = i;
      return ok;
    }
  }
  return ok;
}

#include "signal.h"

bool Manager::runing = true;

void Manager::handleSignal(int signal) {
  (void) signal;
  runing = false;
}

void Manager::timeoutFun()
{
  double now = ft_time();
  double time = TIME_OUT;
  for (int i = 0;i < (int)servers.size(); i++)
  {
    std::map<int , cgi_struct>  &cgi = this->servers[i].cgi;
    std::map<int, double> timeout = this->servers[i].timeout;
    std::map<int, cgi_struct>::iterator it = cgi.begin();
    for (; it != cgi.end(); it++) {
        if (now - timeout[it->first] > time ) {
          int fd_client = it->second.client;
          this->servers[i].clear_cgi(it->first);
          this->servers[i].sendErrorResponse(fd_client, 504,"");
        }
    }

  }
}

void Manager::epoll_management()
{
  signal(SIGINT, Manager::handleSignal);
    this->epoll = epoll_create(1);
    if (this->epoll == -1)
    {
      exit (1);
    }
    this->add_all_servers_to_epoll(); 

    while (Manager::runing) {
      int files = epoll_wait(this->epoll, &this->ev[0], MAX_EVENT, 10);
      for(int i = 0; i < files; i++)
      {
        t_noName ok = this->server_or_client(this->ev[i].data.fd); 
          try
          {
          
          if (ok.flag == NON)
            continue;
          if (ok.flag == SERVER){
            this->servers[ok.index].addClient(this->epoll);
          }
          else if (ok.flag == CLIENT) {
              this->servers[ok.index].run(this->ev[i], this->epoll);
          }
          else if (ok.flag == CGI)
            this->servers[ok.index].run_cgi(this->ev[i].data.fd, this->ev[i].events);
          else if(ok.flag==CGI_WRITE)
            this->servers[ok.index].write_cgi(this->ev[i].data.fd, this->ev[i].events);
          else if (ok.flag == GET)
            this->servers[ok.index].send_file(this->ev[i].data.fd);
          }
          catch(const std::exception& e)
          {
            std::cerr << e.what() << std::endl;
          }
          
      }
      timeoutFun();
    }
    close(this->epoll);
    for (size_t i =0; i < servers.size(); i++) {
      servers[i].cleanup();
    }
}


size_t Manager::getSize() const{
  return this->servers.size();
}

Manager::~Manager()
{

}
