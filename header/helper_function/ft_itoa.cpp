#include "my_lib.hpp"



size_t to_size_t(std::string str) {
       std::stringstream ss(str);
       size_t number;
       ss >> number;
       return number;
}