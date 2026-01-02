#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#include <vector>
#include <cstdint>
#include <chrono>
#include <string>

/**
 * @brief 数据包结构
 */
struct DataPacket {
    uint64_t timestamp;              // 时间戳
    uint32_t sequence;               // 序列号
    std::vector<uint8_t> data;       // 数据内容
    std::string source;              // 数据源
    bool isValid;                    // 数据有效性标志
    
    DataPacket() : timestamp(0), sequence(0), isValid(false) {}
};

/**
 * @brief 检测结果结构
 */
struct DetectionResult {
    uint64_t timestamp;
    uint32_t objectId;
    float confidence;                // 置信度
    float x, y, width, height;      // 位置信息
    std::string label;              // 标签
    
    DetectionResult() : timestamp(0), objectId(0), confidence(0.0f),
                       x(0.0f), y(0.0f), width(0.0f), height(0.0f) {}
};

/**
 * @brief 系统状态
 */
enum class SystemStatus {
    IDLE,
    RUNNING,
    ERROR,
    STOPPED
};

#endif // DATA_TYPES_H

