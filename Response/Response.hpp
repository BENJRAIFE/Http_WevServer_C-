#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "../header/class_header.hpp"
#include "../header/helper_function/my_lib.hpp"
#include "../network/ServerBlock.hpp"


class Response
{
private:
    std::string version;
    int status_code;
    std::string status_message;
    std::string body;
    std::map <std::string ,std::string> headers;
    std::map<int ,std::string> status_messages;

    void initStatusMessages();

public:
    Response();
    Response(int status_code);
    Response(int status_code,const std::string &body);
    ~Response();

    std::string getCurrentTime() ;
    void setStatuscode(int code);
    int getStatuscode()const;
    std::string getStatusMessage()const;
    std::string get_response(const ServerBlock& server);
    void setHeader(const std::string &key,const std::string &value);
    void addHeader(const  std::string &key,const std::string &value);
    std::string getHeader(const std::string &key) const;
    void addDefaultHeaders();

    std::string toString(const ServerBlock& server) ;
    void setBody(const std::string &body);
    void appendBody(const std::string &content );
    std::string getDefaultBody(int code,const ServerBlock& server) const;

    void setContentType(const std::string& content_type);
    void setContentLength(size_t length);
    // void setContentLength();

    // common Response Types
    void setJsonResponse(const std::string& json_data);
    void setHtmlResponse(const std::string& html_content);
    void setTextResponse(const std::string& text_content);
    void setFileResponse(const std::string& file_path);

    std::string getMimeType(const std::string &file_extention);
    void setRedirect(const std::string& location, int code = 302);
    void setPermanentRedirect(const std::string& location);


    void setCookie(const std::string& name, const std::string& value,
                   const std::string& options = "");
};


#endif
