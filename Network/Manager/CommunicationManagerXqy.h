#pragma once
#include "../Socket/ClientSocketXqy.h"
#include "../Socket/ServerSocketXqy.h"
#include <memory>

class CommunicationManagerXqy {
private:
    std::unique_ptr<ClientSocketXqy> clientSocket;
    std::unique_ptr<ServerSocketXqy> serverSocket;
    bool isServer;

public:
    CommunicationManagerXqy(bool asServer, 
                           const std::string& ip, 
                           int port);
    ~CommunicationManagerXqy();

    bool initialize();
    bool sendMessage(const std::string& message);
    std::string receiveMessage();
    void shutdown();
}; 