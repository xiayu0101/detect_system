#ifndef MODULE_FACTORY_H
#define MODULE_FACTORY_H

#include "Module.h"
#include <memory>
#include <string>
#include <map>
#include <functional>

/**
 * @brief 模块工厂 - 使用工厂模式创建模块实例
 */
class ModuleFactory {
public:
    using ModuleCreator = std::function<std::unique_ptr<Module>()>;
    
    /**
     * @brief 获取工厂单例
     */
    static ModuleFactory& getInstance();
    
    /**
     * @brief 注册模块创建器
     * @param type 模块类型
     * @param creator 创建函数
     */
    void registerModule(const std::string& type, ModuleCreator creator);
    
    /**
     * @brief 创建模块实例
     * @param type 模块类型
     * @return 模块指针，失败返回nullptr
     */
    std::unique_ptr<Module> createModule(const std::string& type);
    
    /**
     * @brief 获取已注册的模块类型列表
     */
    std::vector<std::string> getRegisteredTypes() const;
    
    /**
     * @brief 检查模块类型是否已注册
     */
    bool isRegistered(const std::string& type) const;

private:
    ModuleFactory() = default;
    ~ModuleFactory() = default;
    ModuleFactory(const ModuleFactory&) = delete;
    ModuleFactory& operator=(const ModuleFactory&) = delete;
    
    std::map<std::string, ModuleCreator> creators;
};

/**
 * @brief 模块注册宏 - 简化模块注册
 */
#define REGISTER_MODULE(ModuleClass, TypeName) \
    namespace { \
        struct ModuleRegistrar_##ModuleClass { \
            ModuleRegistrar_##ModuleClass() { \
                ModuleFactory::getInstance().registerModule( \
                    TypeName, \
                    []() -> std::unique_ptr<Module> { \
                        return std::make_unique<ModuleClass>(); \
                    } \
                ); \
            } \
        }; \
        static ModuleRegistrar_##ModuleClass g_registrar_##ModuleClass; \
    }

#endif // MODULE_FACTORY_H

