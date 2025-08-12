#include "ServerSocketXqy.h"
#include <ws2tcpip.h>

ServerSocketXqy::ServerSocketXqy(const std::string& ip, int port)
    : SocketBaseXqy(ip, port), clientSocket(INVALID_SOCKET) {
}

ServerSocketXqy::~ServerSocketXqy() {
    disconnect();
}

bool ServerSocketXqy::startListen(int backlog) {
    if (!isValid()) {
        if (!init()) return false;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (bind(socketFd, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        return false;
    }

    return listen(socketFd, backlog) != SOCKET_ERROR;
}

bool ServerSocketXqy::acceptClient() {
    if (!isValid()) return false;

    clientSocket = accept(socketFd, nullptr, nullptr);
    return clientSocket != INVALID_SOCKET;
}

bool ServerSocketXqy::sendMessage(const std::string& message) {
    if (clientSocket == INVALID_SOCKET) return false;
    return send(clientSocket, message.c_str(), message.length(), 0) != SOCKET_ERROR;
}

std::string ServerSocketXqy::receiveMessage() {
    if (clientSocket == INVALID_SOCKET) return "";

    char buffer[1024];
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        return std::string(buffer);
    }
    return "";
}

void ServerSocketXqy::disconnect() {
    if (clientSocket != INVALID_SOCKET) {
        closesocket(clientSocket);
        clientSocket = INVALID_SOCKET;
    }
    cleanup();
} 