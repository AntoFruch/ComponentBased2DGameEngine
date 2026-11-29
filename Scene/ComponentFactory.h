//
// Created by Antonin Fruchet on 05/06/2026.
//

#ifndef COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
#define COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
#include <functional>
#include <unordered_map>

#include "pugixml.hpp"
#include "Components/Component.h"

class ComponentFactory {
public:
    using AttributeMap = std::unordered_map<std::string, std::string>;
    using Creator = std::function<std::unique_ptr<Component>(AttributeMap)>;

    static bool Register(const std::string& name, Creator creator);

    static std::unique_ptr<Component> Create(const std::string& name, const AttributeMap& attributes);

private:
    static std::unordered_map<std::string, Creator>& GetRegistry();
};

#endif //COMPONENT_BASED_ARCH_COMPONENTFACTORY_H
