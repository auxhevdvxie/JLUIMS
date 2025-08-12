#include "ClientSocketXqy.h"
#include <ws2tcpip.h>

ClientSocketXqy::ClientSocketXqy(const std::string& serverIp, int serverPort)
    : SocketBaseXqy(serverIp, serverPort) {
}

ClientSocketXqy::~ClientSocketXqy() {
    disconnect();
}

bool ClientSocketXqy::connectToServer() {
    if (!isValid()) {
        if (!init()) return false;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    inet_pton(AF_INET, ipAddress.c_str(), &serverAddr.sin_addr);

    return connect(socketFd, (sockaddr*)&serverAddr, sizeof(serverAddr)) != SOCKET_ERROR;
}

bool ClientSocketXqy::sendMessage(const std::string& message) {
    if (!isValid()) return false;
    return send(socketFd, message.c_str(), message.length(), 0) != SOCKET_ERROR;
}

std::string ClientSocketXqy::receiveMessage() {
    if (!isValid()) return "";
    
    char buffer[1024];
    int bytesReceived = recv(socketFd, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    }
    return "";
}

void ClientSocketXqy::disconnect() {
    cleanup();
} 