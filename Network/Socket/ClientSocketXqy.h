#pragma once
#include "SocketBaseXqy.h"

class ClientSocketXqy : public SocketBaseXqy {
public:
    ClientSocketXqy(const std::string& serverIp, int serverPort);
    ~ClientSocketXqy();

    bool connectToServer();
    bool sendMessage(const std::string& message);
    std::string receiveMessage();
    void disconnect();
}; 