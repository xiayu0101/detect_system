#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include "DataTypes.h"
#include <string>
#include <memory>
#include <functional>

/**
 * @brief 通信接口基类
 */
class Communication {
public:
    virtual ~Communication() = default;
    
    /**
     * @brief 初始化通信
     * @param config 配置参数
     * @return 是否初始化成功
     */
    virtual bool initialize(const std::string& config) = 0;
    
    /**
     * @brief 发送数据
     * @param data 数据包
     * @return 是否发送成功
     */
    virtual bool send(const DataPacket& data) = 0;
    
    /**
     * @brief 接收数据
     * @param data 接收到的数据包
     * @param timeoutMs 超时时间（毫秒）
     * @return 是否接收成功
     */
    virtual bool receive(DataPacket& data, int timeoutMs = 1000) = 0;
    
    /**
     * @brief 设置接收回调
     */
    virtual void setReceiveCallback(std::function<void(const DataPacket&)> callback) {
        receiveCallback = callback;
    }
    
    /**
     * @brief 关闭通信
     */
    virtual void close() {}
    
protected:
    std::function<void(const DataPacket&)> receiveCallback;
};

/**
 * @brief UDP通信实现（用于嵌入式端和地面端通信）
 */
class UdpCommunication : public Communication {
public:
    UdpCommunication();
    ~UdpCommunication();
    
    bool initialize(const std::string& config) override;
    bool send(const DataPacket& data) override;
    bool receive(DataPacket& data, int timeoutMs = 1000) override;
    void close() override;

private:
    void* socketHandle;  // 使用void*避免暴露平台相关头文件
    std::string localAddress;
    int localPort;
    std::string remoteAddress;
    int remotePort;
    bool isInitialized;
    
    bool initSocket();
    void cleanupSocket();
};

#endif // COMMUNICATION_H

