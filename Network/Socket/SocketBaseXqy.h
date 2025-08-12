#pragma once
#include <winsock2.h>
#include <string>

class SocketBaseXqy {
protected:
    SOCKET socketFd;
    std::string ipAddress;
    int port;
    bool isInitialized;

public:
    SocketBaseXqy(const std::string& ip, int port);
    virtual ~SocketBaseXqy();
    
    bool init();
    void cleanup();
    bool isValid() const;
    
protected:
    bool initWinSock();
}; 