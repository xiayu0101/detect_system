#ifndef PRE_DETECTION_H
#define PRE_DETECTION_H

#include "Module.h"
#include "DataTypes.h"

/**
 * @brief 初步检测模块 - 进行快速检测处理
 */
class PreDetection : public Module {
public:
    PreDetection();
    ~PreDetection() override = default;
    
    bool initialize(const std::string& config) override;
    bool process(const DataPacket& input, DataPacket& output) override;
    std::string getName() const override { return moduleName; }
    std::string getType() const override { return moduleType; }
    
private:
    float detectionThreshold;
    int minObjectSize;
    bool enableFiltering;
    
    bool performDetection(const DataPacket& input, DataPacket& output);
};

#endif // PRE_DETECTION_H

