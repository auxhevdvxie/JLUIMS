#include <iostream>
#include <thread>
#include "../Network/Socket/ServerSocketXqy.h"
#include "../Network/Socket/ClientSocketXqy.h"

void serverThread() {
    ServerSocketXqy server("127.0.0.1", 8888);
    
    std::cout << "Server starting..." << std::endl;
    if (!server.startListen()) {
        std::cout << "Failed to start server" << std::endl;
        return;
    }

    std::cout << "Waiting for client..." << std::endl;
    if (server.acceptClient()) {
        std::cout << "Client connected!" << std::endl;
        
        // 接收消息
        std::string msg = server.receiveMessage();
        std::cout << "Received: " << msg << std::endl;
        
        // 发送响应
        server.sendMessage("Hello from server!");
    }
    
    server.disconnect();
}

void clientThread() {
    // 等待服务器启动
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    ClientSocketXqy client("127.0.0.1", 8888);
    
    std::cout << "Client connecting..." << std::endl;
    if (client.connectToServer()) {
        std::cout << "Connected to server!" << std::endl;
        
        // 发送消息
        client.sendMessage("Hello from client!");
        
        // 接收响应
        std::string response = client.receiveMessage();
        std::cout << "Received: " << response << std::endl;
    }
    
    client.disconnect();
}

int main() {
    // 创建服务器线程和客户端线程
    std::thread server(serverThread);
    std::thread client(clientThread);
    
    // 等待两个线程完成
    server.join();
    client.join();
    
    return 0;
} 