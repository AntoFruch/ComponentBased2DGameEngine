//
// Created by Antonin Fruchet on 25/05/2026.
//

#ifndef COMPONENT_BASED_ARCH_RENDERER_H
#define COMPONENT_BASED_ARCH_RENDERER_H
#include <memory>
#include <string>

#include "Components/ComponentBase.h"
#include "Components/ComponentFactory.h"
#include "SFML/Graphics.hpp"


class Renderer : public ComponentBase<Renderer>
{
    sf::RectangleShape mShape;
    sf::Texture& texture;

    sf::Vector2u spriteSize;
    sf::IntRect cutRect;
    int layer;
    float sortOffsetY;

public:
    Renderer(
        const std::string& texture_path,
        const sf::Vector2f& anchor,
        const sf::Vector2u& spriteSize,
        int layer = 0,
        float sortOffsetY = 0.f
    );
    ~Renderer() override;

    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void render(sf::RenderWindow& window) const;

    void setCutRectPos(unsigned int x, unsigned int y);

    const sf::Vector2u& getSpriteSize() const;
    int getLayer() const;
    float getSortY() const;

private:
    static inline bool s_registered = ComponentFactory::Register(
        "Renderer",
        {
            {"anchorX", "0"},
            {"anchorY", "0"},
            {"layer", "0"},
            {"sortOffsetY", "0"}
        },
        [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component>
        {
            auto ptr = std::make_unique<Renderer>(
                attr.at("src"),
                sf::Vector2f{
                    std::stof(attr.at("anchorX")),
                    std::stof(attr.at("anchorY"))
                },
                sf::Vector2u{
                    static_cast<unsigned int>(std::stoul(attr.at("sprite_w"))),
                    static_cast<unsigned int>(std::stoul(attr.at("sprite_h"))),
                },
                std::stoi(attr.at("layer")),
                std::stof(attr.at("sortOffsetY")));
            return ptr;
        });
};


#endif //COMPONENT_BASED_ARCH_RENDERER_H
