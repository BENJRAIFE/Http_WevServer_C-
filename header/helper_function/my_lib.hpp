
#ifndef MY_LIB_HPP
#define MY_LIB_HPP


#include <iostream>
#include <sstream>
#include <string>
# include <sys/time.h>


std::string     to_string(size_t number);
int             longPrefix(std::string local, std::string link);
size_t          to_size_t(std::string str);
double          ft_time();
#endif
