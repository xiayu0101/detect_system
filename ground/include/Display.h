#ifndef DISPLAY_H
#define DISPLAY_H

#include "Module.h"
#include "DataTypes.h"
#include <vector>

/**
 * @brief 显示模块 - 显示检测结果
 */
class Display : public Module {
public:
    Display();
    ~Display() override = default;
    
    bool initialize(const std::string& config) override;
    bool process(const DataPacket& input, DataPacket& output) override;
    std::string getName() const override { return moduleName; }
    std::string getType() const override { return moduleType; }
    
    void showStatistics() const;
    
private:
    bool enableVisualization;
    int displayInterval;
    uint32_t frameCount;
    uint32_t detectionCount;
    
    void printFrameInfo(const DataPacket& data);
};

#endif // DISPLAY_H

