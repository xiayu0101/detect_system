#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H

#include "Module.h"
#include "DataTypes.h"

/**
 * @brief 数据处理模块 - 进行进一步的数据处理
 */
class DataProcessor : public Module {
public:
    DataProcessor();
    ~DataProcessor() override = default;
    
    bool initialize(const std::string& config) override;
    bool process(const DataPacket& input, DataPacket& output) override;
    std::string getName() const override { return moduleName; }
    std::string getType() const override { return moduleType; }
    
private:
    bool enableNoiseReduction;
    bool enableEnhancement;
    int processingLevel;
    
    void applyNoiseReduction(DataPacket& data);
    void applyEnhancement(DataPacket& data);
};

#endif // DATA_PROCESSOR_H

