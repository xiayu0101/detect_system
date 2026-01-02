#include "Communication.h"
#include <iostream>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#endif

// UDP通信实现
UdpCommunication::UdpCommunication() 
    : socketHandle(nullptr), localPort(0), remotePort(0), isInitialized(false) {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}

UdpCommunication::~UdpCommunication() {
    cleanupSocket();
#ifdef _WIN32
    WSACleanup();
#endif
}

bool UdpCommunication::initialize(const std::string& config) {
    // 解析配置: local_address:port,remote_address:port
    size_t commaPos = config.find(',');
    if (commaPos == std::string::npos) {
        std::cerr << "UDP配置格式错误，应为: local_address:port,remote_address:port" << std::endl;
        return false;
    }
    
    std::string local = config.substr(0, commaPos);
    std::string remote = config.substr(commaPos + 1);
    
    size_t colonPos = local.find(':');
    if (colonPos == std::string::npos) {
        return false;
    }
    localAddress = local.substr(0, colonPos);
    localPort = std::stoi(local.substr(colonPos + 1));
    
    colonPos = remote.find(':');
    if (colonPos == std::string::npos) {
        return false;
    }
    remoteAddress = remote.substr(0, colonPos);
    remotePort = std::stoi(remote.substr(colonPos + 1));
    
    return initSocket();
}

bool UdpCommunication::initSocket() {
#ifdef _WIN32
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == INVALID_SOCKET) {
        return false;
    }
    
    sockaddr_in localAddr;
    memset(&localAddr, 0, sizeof(localAddr));
    localAddr.sin_family = AF_INET;
    localAddr.sin_addr.s_addr = inet_addr(localAddress.c_str());
    localAddr.sin_port = htons(localPort);
    
    if (bind(sock, (sockaddr*)&localAddr, sizeof(localAddr)) == SOCKET_ERROR) {
        closesocket(sock);
        return false;
    }
    
    // 设置非阻塞
    u_long mode = 1;
    ioctlsocket(sock, FIONBIO, &mode);
    
    socketHandle = reinterpret_cast<void*>(sock);
#else
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        return false;
    }
    
    sockaddr_in localAddr;
    memset(&localAddr, 0, sizeof(localAddr));
    localAddr.sin_family = AF_INET;
    localAddr.sin_addr.s_addr = inet_addr(localAddress.c_str());
    localAddr.sin_port = htons(localPort);
    
    if (bind(sock, (sockaddr*)&localAddr, sizeof(localAddr)) < 0) {
        close(sock);
        return false;
    }
    
    // 设置非阻塞
    fcntl(sock, F_SETFL, O_NONBLOCK);
    
    socketHandle = reinterpret_cast<void*>(sock);
#endif
    
    isInitialized = true;
    return true;
}

bool UdpCommunication::send(const DataPacket& data) {
    if (!isInitialized) {
        return false;
    }
    
#ifdef _WIN32
    SOCKET sock = reinterpret_cast<SOCKET>(socketHandle);
#else
    int sock = reinterpret_cast<intptr_t>(socketHandle);
#endif
    
    sockaddr_in remoteAddr;
    memset(&remoteAddr, 0, sizeof(remoteAddr));
    remoteAddr.sin_family = AF_INET;
    remoteAddr.sin_addr.s_addr = inet_addr(remoteAddress.c_str());
    remoteAddr.sin_port = htons(remotePort);
    
    // 发送数据包（简化版本，实际应该序列化）
    uint32_t size = static_cast<uint32_t>(data.data.size() + sizeof(data.timestamp) + sizeof(data.sequence));
    std::vector<uint8_t> buffer(size);
    memcpy(buffer.data(), &data.timestamp, sizeof(data.timestamp));
    memcpy(buffer.data() + sizeof(data.timestamp), &data.sequence, sizeof(data.sequence));
    memcpy(buffer.data() + sizeof(data.timestamp) + sizeof(data.sequence), data.data.data(), data.data.size());
    
#ifdef _WIN32
    int sent = sendto(sock, (const char*)buffer.data(), size, 0, 
                      (sockaddr*)&remoteAddr, sizeof(remoteAddr));
    return sent > 0;
#else
    ssize_t sent = sendto(sock, buffer.data(), size, 0, 
                          (sockaddr*)&remoteAddr, sizeof(remoteAddr));
    return sent > 0;
#endif
}

bool UdpCommunication::receive(DataPacket& data, int timeoutMs) {
    if (!isInitialized) {
        return false;
    }
    
#ifdef _WIN32
    SOCKET sock = reinterpret_cast<SOCKET>(socketHandle);
#else
    int sock = reinterpret_cast<intptr_t>(socketHandle);
#endif
    
    char buffer[4096];
    sockaddr_in fromAddr;
    socklen_t addrLen = sizeof(fromAddr);
    
#ifdef _WIN32
    int received = recvfrom(sock, buffer, sizeof(buffer), 0, 
                           (sockaddr*)&fromAddr, &addrLen);
    if (received <= 0) {
        return false;
    }
#else
    ssize_t received = recvfrom(sock, buffer, sizeof(buffer), 0, 
                               (sockaddr*)&fromAddr, &addrLen);
    if (received <= 0) {
        return false;
    }
#endif
    
    // 解析数据包（简化版本）
    if (received >= static_cast<int>(sizeof(data.timestamp) + sizeof(data.sequence))) {
        memcpy(&data.timestamp, buffer, sizeof(data.timestamp));
        memcpy(&data.sequence, buffer + sizeof(data.timestamp), sizeof(data.sequence));
        data.data.assign(buffer + sizeof(data.timestamp) + sizeof(data.sequence), 
                        buffer + received);
        data.isValid = true;
        return true;
    }
    
    return false;
}

void UdpCommunication::cleanupSocket() {
    if (socketHandle) {
#ifdef _WIN32
        closesocket(reinterpret_cast<SOCKET>(socketHandle));
#else
        close(reinterpret_cast<intptr_t>(socketHandle));
#endif
        socketHandle = nullptr;
    }
    isInitialized = false;
}

void UdpCommunication::close() {
    cleanupSocket();
}

