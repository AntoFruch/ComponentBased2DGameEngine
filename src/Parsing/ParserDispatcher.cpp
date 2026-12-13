//
// Created by Antonin Fruchet on 25/11/2026.
//

#include "CBGE-2D/Parsing/ParserDispatcher.h"

std::string resolveFileType(std::string_view path)
{
    const auto dotPos = path.find_last_of('.');
    if (dotPos == std::string_view::npos || dotPos + 1 >= path.size())
    {
        return {};
    }

    const auto slashPos = path.find_last_of("/\\");
    if (slashPos != std::string_view::npos && dotPos < slashPos)
    {
        return {};
    }

    return std::string(path.substr(dotPos + 1));
}

template <typename Func>
auto ParserDispatcher::dispatchByExtension(std::string_view filePath, Func invoke)
{
    const std::string extension = resolveFileType(filePath);

    if (extension == "xml") {
        return invoke(xml);
    }

    throw IllegalOperationException(std::format("file format {} not supported", extension));
}

std::unique_ptr<Scene> ParserDispatcher::parseScene(const std::string& filePath, PrefabManager& manager)
{
    return dispatchByExtension(filePath, [&](auto& parser)
    {
        return parser.parseScene(filePath, manager);
    });
}

std::vector<std::unique_ptr<GameObject>> ParserDispatcher::parsePrefab(std::string_view filePath)
{
    return dispatchByExtension(filePath, [&](auto& parser)
    {
        return parser.parsePrefab(filePath);
    });
}

std::unordered_map<std::string, std::unique_ptr<InputAction>> ParserDispatcher::parseInputAction(
    std::string_view filePath)
{
    return dispatchByExtension(filePath, [&](auto& parser)
    {
        return parser.parseInputAction(filePath);
    });
}

std::unique_ptr<AnimatorGraph> ParserDispatcher::parseAnimationGraph(std::string_view filePath)
{
    return dispatchByExtension(filePath, [&](auto& parser)
    {
        return parser.parseAnimationGraph(filePath);
    });
}

