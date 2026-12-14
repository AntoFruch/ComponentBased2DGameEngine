//
// Created by Antonin Fruchet on 25/05/2026.
//

#include "CBGE-2D/Components/Renderer.h"

#include <iostream>

#include "CBGE-2D/Components/Collider.h"
#include "CBGE-2D/AppContext.h"

Renderer::Renderer(
    const std::string& texture_path,
    const sf::Vector2f& anchor,
    const sf::Vector2u& spriteSize,
    int layer,
    float sortOffsetY)
    : layer(layer), sortOffsetY(sortOffsetY), spriteSize(spriteSize), texture(AppContext::instance()->resource_manager()->getTexture(texture_path))
{
    const auto size = static_cast<sf::Vector2f>(spriteSize);
    this->mShape.setSize(size);
    this->mShape.setOrigin(anchor + size / 2.f);

    this->mShape.setTexture(&texture);
}

Renderer::~Renderer()
{
    if (auto* rm = AppContext::instance()->render_manager())
    {
        rm->unregisterRenderer(this);
    }
}

void Renderer::Start()
{
    AppContext::instance()->render_manager()->registerRenderer(this);
    cutRect.size = static_cast<sf::Vector2i>(spriteSize);
    setCutRectPos(0, 0);
    mShape.setTextureRect(cutRect);
}

void Renderer::Update(const sf::Time& elapsedTime)
{
    mShape.setPosition(gameObject->transform.getWorldPosition());
    mShape.setRotation(gameObject->transform.getWorldRotation());
    mShape.setScale(gameObject->transform.getWorldScale());
}

void Renderer::render(sf::RenderTarget& target) const
{
    target.draw(mShape);
}

void Renderer::setCutRectPos(unsigned int x, unsigned int y)
{
    cutRect.position = sf::Vector2i{static_cast<int>(x*spriteSize.x), static_cast<int>(y*spriteSize.y)};
    mShape.setTextureRect(cutRect);
}

const sf::Vector2u& Renderer::getSpriteSize() const
{
    return spriteSize;
}

int Renderer::getLayer() const
{
    return layer;
}

float Renderer::getSortY() const
{
    return gameObject->transform.getWorldPosition().y + sortOffsetY;
}
