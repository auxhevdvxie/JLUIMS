#pragma once
#include <string>

class NetworkConfigXqy {
private:
    static const std::string DEFAULT_IP;
    static const int DEFAULT_PORT;

public:
    static std::string getDefaultIP();
    static int getDefaultPort();
    static bool validateIP(const std::string& ip);
    static bool validatePort(int port);
}; 