#include "../network/server.hpp"
#include "../header/class_header.hpp"
#include "../header/helper_function/my_lib.hpp"




int Server::match_location(std::string path)
{
    const std::vector<LocationBlock>& locations = this->data.getLocations();
    int max = -1;
    int best_match = -1;
    for(size_t i = 0 ; i < locations.size(); i++)
    {
        if (locations[i].getPath()  == path)
            return i;   
        int index = longPrefix(locations[i].getPath(), path );
        if (index == 0 && max == -1)
        {
            max = i;
            best_match  = index;
        }
        if ((path[index +1] == '/') && best_match < index)
        {
            max = i;
            best_match  = index;
        }
    }

    return max;
}




e_Status status(std::string & path)
{
    struct stat s;
    if(stat(path.c_str(), &s) == -1)
        return _FAILER;
    switch (s.st_mode &S_IFMT )
    {
    case S_IFREG: return _FILE;
        break;
    case S_IFDIR:  return _DIR;
        break;
    default: return _UNKNOW;
        break;
    }
}
bool pathExists(const char * path)
{
    return (access(path, F_OK) == 0);
}

std::string Server::listFile(std::string path)
{
    std::cerr << "hereeeeeeeeee\n";
    DIR* dir = opendir(path.c_str());
    struct  dirent* a;
    std::string message = "<html><head></head><body>";
    std::cerr << "hereeeee       eeeee\n";
    
    while (dir && (a = readdir(dir)) != NULL)
    {
        std::cerr << "hereeeee       zzzzzzzzzzzzzz        eeeee\n";
        std::string name(a->d_name);
        if (name == "." || name == "..")
            continue;
        std::string path_(path + name);
        if(status(path_ ) == _FILE)
        {
            message += "<li><a href=\"" +  name + "\">" + name + "</a></li>";
        }
        else
            message += "<li><a href=\"" +  name + "/" + "\">" + name + "/" + "</a></li>";
            
    }
    closedir(dir);
    message += "</body></html>";
    return message;
    
}
