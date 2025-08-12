#pragma once
#include "SocketBaseXqy.h"

class ServerSocketXqy : public SocketBaseXqy {
private:
    SOCKET clientSocket;

public:
    ServerSocketXqy(const std::string& ip, int port);
    ~ServerSocketXqy();

    bool startListen(int backlog = 5);
    bool acceptClient();
    bool sendMessage(const std::string& message);
    std::string receiveMessage();
    void disconnect();
}; 