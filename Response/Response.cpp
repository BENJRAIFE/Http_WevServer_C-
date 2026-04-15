#include "Response.hpp"
#include <iostream>


Response::Response() : version("HTTP/1.0"), status_code(200), status_message("OK") {
    // status_message[status_code] = "OK";
    status_messages[200] = "OK";
    status_messages[201] = "Created";
    status_messages[204] = "No Content";
    status_messages[301] = "Moved Permanently";
    status_messages[302] = "Found";
    status_messages[400] = "Bad Request";
    status_messages[401] = "Unauthorized";
    status_messages[403] = "Forbidden";
    status_messages[404] = "Not Found";
    status_messages[405] = "Method Not Allowed";
    status_messages[413] = "Payload Too Large";
    status_messages[500] = "Internal Server Error";
    status_messages[501] = "Not Implemented";
    status_messages[502] = "Bad Gateway";
    status_messages[503] = "Service Unavailable";
    addDefaultHeaders();
}

Response::Response(int status_code) : version("HTTP/1.0"), status_code(status_code) {
    status_messages[200] = "OK";
    status_messages[201] = "Created";
    status_messages[204] = "No Content";
    status_messages[301] = "Moved Permanently";
    status_messages[302] = "Found";
    status_messages[400] = "Bad Request";
    status_messages[401] = "Unauthorized";
    status_messages[403] = "Forbidden";
    status_messages[404] = "Not Found";
    status_messages[405] = "Method Not Allowed";
    status_messages[413] = "Payload Too Large";
    status_messages[500] = "Internal Server Error";
    status_messages[501] = "Not Implemented";
    status_messages[502] = "Bad Gateway";
    status_messages[504] = "Gateway Timeout";
    status_messages[503] = "Service Unavailable";
    status_message = status_messages[status_code];
    addDefaultHeaders();
}

Response::Response(int code, const std::string& body) : version("HTTP/1.0"), status_code(code )
{
    status_messages[200] = "OK";
    status_messages[201] = "Created";
    status_messages[204] = "No Content";
    status_messages[301] = "Moved Permanently";
    status_messages[302] = "Found";
    status_messages[400] = "Bad Request";
    status_messages[401] = "Unauthorized";
    status_messages[403] = "Forbidden";
    status_messages[404] = "Not Found";
    status_messages[405] = "Method Not Allowed";
    status_messages[413] = "Payload Too Large";
    status_messages[500] = "Internal Server Error";
    status_messages[501] = "Not Implemented";
    status_messages[502] = "Bad Gateway";
    status_messages[503] = "Service Unavailable";
    status_messages[504] = "Gateway Timeout";
    status_message = status_messages[status_code];
    this->body=body;
    addDefaultHeaders();
}

Response::~Response() {}

void Response::initStatusMessages() {
    status_messages[200] = "OK";
    status_messages[201] = "Created";
    status_messages[204] = "No Content";
    status_messages[301] = "Moved Permanently";
    status_messages[302] = "Found";
    status_messages[400] = "Bad Request";
    status_messages[401] = "Unauthorized";
    status_messages[403] = "Forbidden";
    status_messages[404] = "Not Found";
    status_messages[405] = "Method Not Allowed";
    status_messages[413] = "Payload Too Large";
    status_messages[500] = "Internal Server Error";
    status_messages[501] = "Not Implemented";
    status_messages[502] = "Bad Gateway";
    status_messages[503] = "Service Unavailable";
    status_messages[504] = "Gateway Timeout";
}

void Response::setStatuscode(int code) {
    status_code = code;
    if (status_messages.find(code) != status_messages.end()) {
        status_message = status_messages[code];
    } else {
        status_message = "Unknown Status";
    }
}

int Response::getStatuscode() const {
    return status_code;
}

std::string Response::getStatusMessage() const {
    return status_message;
}

std::string Response::get_response(const ServerBlock& server) {
    if (body.empty() && status_code >= 400) {
        setHtmlResponse(getDefaultBody(status_code,server));
    }
    if (headers.find("Server") == headers.end()) {
        setHeader("Server", "webserv/1.0");
    }

    if (headers.find("Date") == headers.end()) {
        setHeader("Date", getCurrentTime());
    }
    if (headers.find("Content-Length") == headers.end()) {
        setContentLength(getDefaultBody(status_code,server).length());
    }

    if (headers.find("Content-Type") == headers.end()) {
        setContentType("text/html; charset=utf-8");
    }


    return toString(server);
}

void Response::setHeader(const std::string &key, const std::string &value) {
    headers[key] = value;
}

void Response::addHeader(const std::string &key, const std::string &value) {
    if (headers.find(key) == headers.end())
        headers[key] = value;
    else
        headers[key] += "," + value;
}

std::string Response::getCurrentTime() {
    time_t now = time(0);
    struct tm *gmt = gmtime(&now);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%a, %d %b %Y %H:%M:%S GMT", gmt);
    return std::string(buffer);
}

void Response::addDefaultHeaders() {
    setHeader("Server", "webserv/1.0");
    setHeader("Date", getCurrentTime());
}


void Response::setContentLength(size_t length) {
    setHeader("Content-Length", to_string(length));

}

void Response::setContentType(const std::string &content_type) {
    setHeader("Content-Type", content_type);
}

void Response::setJsonResponse(const std::string &json_data) {
    setContentType("application/json");
    (void)json_data;
}

void Response::setHtmlResponse(const std::string &html_content) {
    setContentType("text/html; charset=utf-8");
    (void)html_content;
}

void Response::setTextResponse(const std::string &text_content) {
    setContentType("text/plain; charset=utf-8");
    (void)text_content;
}

std::string Response::toString(const ServerBlock& server) {
    std::ostringstream response;

    // Status line
    response << version << " " << status_code << " " << status_messages[status_code] << "\r\n";
    // headers
    typedef std::map<std::string, std::string>::const_iterator itr;
    for (itr it = headers.begin(); it != headers.end(); ++it) {
        response << it->first << ": " << it->second << "\r\n";
    }
    setContentLength(getDefaultBody(status_code,server).length());
    response << "\r\n"; // empty line
    response << getDefaultBody(status_code,server);


    return response.str();
}


std::string Response::getDefaultBody(int code,const ServerBlock& server) const {

  
    std::string filepath = server.getErrorPagePath(code);
    
    if(!filepath.empty())
    {
        std::ifstream myfile(filepath.c_str(),std::ios::binary);
        if(myfile.is_open())
        {
            std::string content((std::istreambuf_iterator<char>(myfile)),
                            std::istreambuf_iterator<char>());
            return content;
        }
}

    std::map<int, std::string> bodymap;
    bodymap[200] = "errorPage/200.html";
    bodymap[201] = "errorPage/201.html";
    bodymap[204] = "errorPage/204.html";
    bodymap[400] = "errorPage/400.html";
    bodymap[401] = "errorPage/401.html";
    bodymap[403] = "errorPage/403.html";
    bodymap[404] = "errorPage/404.html";
    bodymap[405] = "errorPage/405.html";
    bodymap[500] = "errorPage/500.html";
    bodymap[501] = "errorPage/501.html";
    bodymap[502] = "errorPage/502.html";
    bodymap[503] = "errorPage/503.html";
    bodymap[301] = "errorPage/301.html";
    bodymap[504] = "errorPage/504.html";
    bodymap[413] = "errorPage/413.html";
    if (bodymap.count(code))
    {
        std::ifstream file(bodymap[code].c_str());
        if (file.is_open()) {
            std::string content((std::istreambuf_iterator<char>(file)),
                            std::istreambuf_iterator<char>());
            return content;
        }
        else
        {
            bodymap[200] = "<html><body><h1>200 OK</h1></body></html>";
            bodymap[201] = "<html><body><h1>201 Created</h1></body></html>";
            bodymap[204] = "<html><body><h1>204 No Content</h1></body></html>";
            bodymap[400] = "<html><body><h1>400 Bad Request</h1></body></html>";
            bodymap[401] = "<html><body><h1>401 Unauthorized</h1></body></html>";
            bodymap[403] = "<html><body><h1>403 Forbidden</h1></body></html>";
            bodymap[404] = "<html><body><h1>404 Not Found</h1></body></html>";
            bodymap[405] = "<html><body><h1>405 Method Not Allowed</h1></body></html>";
            bodymap[500] = "<html><body><h1>500 Internal Server Error</h1></body></html>";
            bodymap[501] = "<html><body><h1>501 Not Implemented</h1></body></html>";
            bodymap[502] = "<html><body><h1>502 Bad Gateway</h1></body></html>";
            bodymap[503] = "<html><body><h1>503 Service Unavailable</h1></body></html>";
            bodymap[413] = "<html><body><h1>413 Payload Too Larg</h1></body></html>";
            if (bodymap.count(code))
                return bodymap[code];
        }
    }

    return "<html><body><h1>Unknown Error</h1></body></html>";
}

std::string Response::getMimeType(const std::string &file_ext)
{
    if (file_ext == ".html" || file_ext == ".htm") return "text/html";
    if (file_ext == ".css") return "text/css";
    if (file_ext == ".json") return "application/json";
    if (file_ext == ".js") return "application/javascript";
    if (file_ext == ".png") return "image/png";
    if (file_ext == ".jpg" || file_ext == ".jpeg") return "image/jpeg";
    if (file_ext == ".pdf") return "application/pdf";
    if (file_ext == ".txt") return "text/plain";
    return "application/octet-stream";
}
