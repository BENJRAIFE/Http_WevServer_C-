#ifndef CLASS_HEADER_HPP
#define CLASS_HEADER_HPP


#define MAX_EVENT 10000

#include <iostream>
#include <string>
#include <cstring>
#include <algorithm> 
#include <unistd.h>
#include <fcntl.h>

#include <sys/socket.h>
#include <sys/epoll.h>
#include <sys/un.h>
#include <sys/types.h>
#include <exception>
#include <netinet/in.h>
#include <netdb.h> 
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h> 

#include <ctime>
#include <iomanip>
#include <sstream>
#include <vector>
#include <map>
#include <fstream>
#include <cstdlib>
#include <cstdio>
// #include "../header/helper_function/my_lib.hpp"
#define TIME_OUT 10000;
enum e_Status {
    _FILE,
    _DIR,
    _UNKNOW,
    _FAILER,

    
};

#endif 
