//
// Created by Antonin Fruchet on 22/06/2026.
//
#include "Component.h"

#include "Scene/GameObject.h"
#include "Components/Collider.h"

void Component::Start()
{
    if (Collider* collider = gameObject->getComponent<Collider>(); collider!=nullptr)
    {
        collider->getTriggerEnterSignal().connect(this, &Component::OnTriggerEnter);
        collider->getTriggerStaySignal().connect(this, &Component::OnTriggerStay);
        collider->getTriggerExitSignal().connect(this, &Component::OnTriggerExit);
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
