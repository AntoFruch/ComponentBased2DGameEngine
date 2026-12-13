//
// Created by Antonin Fruchet on 22/06/2026.
//
#include "CBGE-2D/Components/Component.h"

#include "CBGE-2D/Scene/GameObject.h"
#include "CBGE-2D/Components/Collider.h"

Component::~Component()
{
    if (Collider* collider = gameObject->getComponent<Collider>(); collider!=nullptr)
    {
        collider->getTriggerEnterSignal().disconnect(colliderEnterConnectionId);
        collider->getTriggerStaySignal().disconnect(colliderStayConnectionId);
        collider->getTriggerExitSignal().disconnect(colliderExitConnectionId);
    }
}

void Component::Start()
{
    if (Collider* collider = gameObject->getComponent<Collider>(); collider!=nullptr)
    {
        colliderEnterConnectionId = collider->getTriggerEnterSignal().connect(this, &Component::OnTriggerEnter);
        colliderStayConnectionId = collider->getTriggerStaySignal().connect(this, &Component::OnTriggerStay);
        colliderExitConnectionId = collider->getTriggerExitSignal().connect(this, &Component::OnTriggerExit);
    }
}

void Component::Update(const sf::Time& elapsedTime)
{
}

void Component::setParent(GameObject* go)
{
    gameObject = go;
}

void Component::OnTriggerEnter(std::vector<Collider*>)
{
}

void Component::OnTriggerStay(std::vector<Collider*>)
{
}

void Component::OnTriggerExit(std::vector<Collider*>)
{

}
