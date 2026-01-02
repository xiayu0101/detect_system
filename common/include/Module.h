#ifndef MODULE_H
#define MODULE_H

#include <string>
#include <memory>
#include <vector>
#include "DataTypes.h"

/**
 * @brief 模块基类 - 所有功能模块的抽象接口
 */
class Module {
public:
    virtual ~Module() = default;
    
    /**
     * @brief 初始化模块
     * @param config 配置参数
     * @return 是否初始化成功
     */
    virtual bool initialize(const std::string& config) = 0;
    
    /**
     * @brief 处理数据
     * @param input 输入数据
     * @param output 输出数据
     * @return 是否处理成功
     */
    virtual bool process(const DataPacket& input, DataPacket& output) = 0;
    
    /**
     * @brief 获取模块名称
     */
    virtual std::string getName() const = 0;
    
    /**
     * @brief 获取模块类型
     */
    virtual std::string getType() const = 0;
    
    /**
     * @brief 清理资源
     */
    virtual void cleanup() {}
    
protected:
    std::string moduleName;
    std::string moduleType;
};

#endif // MODULE_H

