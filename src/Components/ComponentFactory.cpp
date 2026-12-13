//
// Created by Antonin Fruchet on 05/06/2026.
//

#include "CBGE-2D/Components/ComponentFactory.h"
#include <format>
#include <unordered_map>
#include <utility>

#include "CBGE-2D/exceptions/IllegalOperationException.h"

std::unique_ptr<Component> ComponentFactory::Create(const std::string& name, const AttributeMap& attributes)
{
    auto& registry = GetRegistry();
    if (auto it = registry.find(name); it != registry.end()) {
        AttributeMap mergedAttributes = it->second.defaults;
        for (const auto& [attributeName, value] : attributes) {
            mergedAttributes.insert_or_assign(attributeName, value);
        }
        return it->second.creator(std::move(mergedAttributes));
    }
    throw IllegalOperationException(std::format("Class {} does not exist.", name));
}

bool ComponentFactory::Register(const std::string& name, Defaults defaults, Creator creator)
{
    auto& registry = GetRegistry();

    if (!registry.contains(name)) {
        registry.emplace(name, Registration{std::move(defaults), std::move(creator)});
        return true;
    }
    throw IllegalOperationException(std::format("Class {} is already register, two components cannot have the same name", name));
}

std::unordered_map<std::string, ComponentFactory::Registration>& ComponentFactory::GetRegistry()
{
    static std::unordered_map<std::string, Registration> registry;
    return registry;
}
