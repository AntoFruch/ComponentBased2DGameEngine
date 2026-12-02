//
// Created by Antonin Fruchet on 05/06/2026.
//

#ifndef COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
#define COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
#include <functional>
#include <unordered_map>

#include "Components/Component.h"

class ComponentFactory {
public:
    using AttributeMap = std::unordered_map<std::string, std::string>;
    using Defaults = AttributeMap;
    using Creator = std::function<std::unique_ptr<Component>(AttributeMap)>;

    static bool Register(const std::string& name, Defaults defaults, Creator creator);

    static std::unique_ptr<Component> Create(const std::string& name, const AttributeMap& attributes);

private:
    struct Registration {
        Defaults defaults;
        Creator creator;
    };

    static std::unordered_map<std::string, Registration>& GetRegistry();
};

#endif //COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
