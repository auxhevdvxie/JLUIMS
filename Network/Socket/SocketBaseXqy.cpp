#include "SocketBaseXqy.h"
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

SocketBaseXqy::SocketBaseXqy(const std::string& ip, int port) 
    : ipAddress(ip), port(port), socketFd(INVALID_SOCKET), isInitialized(false) {
}

SocketBaseXqy::~SocketBaseXqy() {
    cleanup();
}

bool SocketBaseXqy::init() {
    if (!initWinSock()) return false;
    
    socketFd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socketFd == INVALID_SOCKET) {
        return false;
    }
    
    isInitialized = true;
    return true;
}

bool SocketBaseXqy::initWinSock() {
    WSADATA wsaData;
    return WSAStartup(MAKEWORD(2, 2), &wsaData) == 0;
}

void SocketBaseXqy::cleanup() {
    if (socketFd != INVALID_SOCKET) {
        closesocket(socketFd);
        socketFd = INVALID_SOCKET;
    }
    WSACleanup();
    isInitialized = false;
}

bool SocketBaseXqy::isValid() const {
    return isInitialized && socketFd != INVALID_SOCKET;
} 