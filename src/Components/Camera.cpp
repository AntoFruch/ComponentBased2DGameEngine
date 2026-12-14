//
// Created by Antonin Fruchet on 04/06/2026.
//

#include "CBGE-2D/Components/Camera.h"
#include "CBGE-2D/AppContext.h"

Camera::~Camera()
{
    if (auto* rm = AppContext::instance()->render_manager())
    {
        rm->unsetMainCamera(this);
    }
}

void Camera::Start()
{
    Component::Start();
    AppContext::instance()->render_manager()->setMainCamera(this);
}

void Camera::Update(const sf::Time& elapsedTime)
{
    Component::Update(elapsedTime);
    m_view.setCenter(gameObject->transform.getWorldPosition());
}

void Camera::updateSize(sf::Vector2u size)
{
    float windowRatio = static_cast<float>(size.x) / static_cast<float>(size.y);
    auto newWidth = windowRatio * AppContext::instance()->render_manager()->referenceHeight;
    m_view.setSize(sf::Vector2f{newWidth, AppContext::instance()->render_manager()->referenceHeight});
}

void Camera::applyView(sf::RenderTarget& target) const
{
    target.setView(m_view);
}
