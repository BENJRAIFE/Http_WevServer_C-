#include "LocationBlock.hpp"



LocationBlock::LocationBlock() :  _has_root(false), _has_index(false), _autoindex(false), _client_max_body_size(1024 * 1024 * 1024)
{}

LocationBlock::LocationBlock(const LocationBlock& obj)
    : _path(obj._path),
      _has_root(obj._has_root),
      _has_index(obj._has_index),
      _methods(obj._methods),
      _root(obj._root),
      _index_files(obj._index_files),
      _autoindex(obj._autoindex),
      _cgi_extensions(obj._cgi_extensions),
      _upload_dir(obj._upload_dir),
      _client_max_body_size(obj._client_max_body_size),
      _return_code(obj._return_code),
      _return_url(obj._return_url)
{}

LocationBlock& LocationBlock::operator=(const LocationBlock& obj)
{
    if (this != &obj) {
        _path = obj._path;
        _has_root = obj._has_root;
        _has_index = obj._has_index;
        _methods = obj._methods;
        _root = obj._root;
        _index_files = obj._index_files;
        _autoindex = obj._autoindex;
        _cgi_extensions = obj._cgi_extensions;
        _upload_dir = obj._upload_dir;
        _client_max_body_size = obj._client_max_body_size;
        _return_code = obj._return_code;
        _return_url = obj._return_url;
    }
    return *this;
}

LocationBlock::~LocationBlock()
{}

// Getters
std::string LocationBlock::getPath() const { return _path; }
std::vector<std::string> LocationBlock::getMethods() const { return _methods; }
std::string LocationBlock::getRoot() const { return _root; }
std::vector<std::string> LocationBlock::getIndexFiles() const { return _index_files; }
bool LocationBlock::getAutoindex() const { return _autoindex; }
std::string LocationBlock::getUploadDir() const { return _upload_dir; }
size_t LocationBlock::getClientMaxBodySize() const { return _client_max_body_size; }
int LocationBlock::getReturnCode() const { return _return_code; }
std::string LocationBlock::getReturnUrl() const { return _return_url; }
bool LocationBlock::hasRoot() const { return _has_root; }
bool LocationBlock::hasIndex() const { return _has_index; }

void LocationBlock::addCgiExtension(const std::string& extension, const std::string& interpreterPath) {
    _cgi_extensions[extension] = interpreterPath;
}

const std::map<std::string, std::string>& LocationBlock::getCgiExtensions() const {
    return _cgi_extensions;
}


// Setters
void LocationBlock::setPath(const std::string& path) { _path = path; }
void LocationBlock::setMethods(const std::vector<std::string>& methods) { _methods = methods; }
void LocationBlock::setRoot(const std::string& root) { _root = root; _has_root = true;}
void LocationBlock::setIndexFiles(const std::vector<std::string>& indexFiles) { _index_files = indexFiles; _has_index = true;}
void LocationBlock::setAutoindex(bool autoindex) { _autoindex = autoindex; }
void LocationBlock::setUploadDir(const std::string& uploadDir) { _upload_dir = uploadDir; }
void LocationBlock::setClientMaxBodySize(size_t size) { _client_max_body_size = size; }
void LocationBlock::setReturnCode(int code) { _return_code = code; }
void LocationBlock::setReturnUrl(const std::string& returnUrl) { _return_url = returnUrl; }
void LocationBlock::setHasRoot(bool has_root) { _has_root = has_root;}
void LocationBlock::setHasIndex(bool has_index) {_has_index = has_index;}
