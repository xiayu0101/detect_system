#include "ModuleFactory.h"
#include <algorithm>

ModuleFactory& ModuleFactory::getInstance() {
    static ModuleFactory instance;
    return instance;
}

void ModuleFactory::registerModule(const std::string& type, ModuleCreator creator) {
    creators[type] = creator;
}

std::unique_ptr<Module> ModuleFactory::createModule(const std::string& type) {
    auto it = creators.find(type);
    if (it != creators.end()) {
        return it->second();
    }
    return nullptr;
}

std::vector<std::string> ModuleFactory::getRegisteredTypes() const {
    std::vector<std::string> types;
    for (const auto& pair : creators) {
        types.push_back(pair.first);
    }
    return types;
}

bool ModuleFactory::isRegistered(const std::string& type) const {
    return creators.find(type) != creators.end();
}

