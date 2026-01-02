#ifndef DATA_RECEIVER_H
#define DATA_RECEIVER_H

#include "Module.h"
#include <vector>
#include <random>

/**
 * @brief 数据接收模块 - 模拟接收传感器数据
 */
class DataReceiver : public Module {
public:
    DataReceiver();
    ~DataReceiver() override = default;
    
    bool initialize(const std::string& config) override;
    bool process(const DataPacket& input, DataPacket& output) override;
    std::string getName() const override { return moduleName; }
    std::string getType() const override { return moduleType; }
    
private:
    uint32_t sequenceCounter;
    std::mt19937 randomGen;
    int dataSize;
    int sampleRate;
};

#endif // DATA_RECEIVER_H

