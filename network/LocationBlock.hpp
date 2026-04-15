#ifndef LOCATIONBLOCK_HPP
#define LOCATIONBLOCK_HPP
#include "../header/class_header.hpp"

class LocationBlock {
  private:
    std::string _path;
    bool _has_root;
    bool _has_index;
    std::vector<std::string> _methods;
    std::string _root;
    std::vector<std::string> _index_files;
    bool _autoindex;
    std::map<std::string, std::string> _cgi_extensions;
    std::string _upload_dir;
    size_t _client_max_body_size;
    int _return_code;
    std::string _return_url;
  public:
    LocationBlock();
    LocationBlock(LocationBlock const &obj);
    LocationBlock& operator=(const LocationBlock& obj);
    ~LocationBlock();
    void just_this_error();

    // ----->  fix the root and index for the location block so it will work with the server default's
    bool hasRoot() const;
    bool hasIndex() const;

    void setHasRoot(bool has_root);
    void setHasIndex(bool has_index);

    // getters
    std::string getPath() const;
    std::vector<std::string> getMethods() const;
    std::string getRoot() const;
    std::vector<std::string> getIndexFiles() const;
    bool getAutoindex() const;
    std::string getUploadDir() const;
    size_t getClientMaxBodySize() const;
    int getReturnCode() const;
    std::string getReturnUrl() const;

    void addCgiExtension(const std::string& extension, const std::string& interpreterPath);
    const std::map<std::string, std::string>& getCgiExtensions() const;

    // setters
    void setPath(const std::string& path);
    void setMethods(const std::vector<std::string>& methods);
    void setRoot(const std::string& root);
    void setIndexFiles(const std::vector<std::string>& indexFiles);
    void setAutoindex(bool autoindex);
    void setUploadDir(const std::string& uploadDir);
    void setClientMaxBodySize(size_t size);
    void setReturnCode(int code);
    void setReturnUrl(const std::string& returnUrl);
};

#endif
