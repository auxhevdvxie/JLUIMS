#pragma once
#include <string>

class MessageHandlerXqy {
public:
    static std::string formatMessage(const std::string& content, 
                                   const std::string& senderId, 
                                   const std::string& receiverId);
    
    static bool parseMessage(const std::string& message, 
                           std::string& content,
                           std::string& senderId, 
                           std::string& receiverId);
}; 