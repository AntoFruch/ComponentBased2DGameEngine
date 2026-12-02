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
        collider->getTriggerSignal().connect(this, &Component::OnTriggerEnter);
    }
}

void Component::Update(const sf::Time& elapsedTime)
{
}

void Component::setParent(GameObject* go)
{
    gameObject = go;
}

void Component::OnTriggerEnter(std::vector<Collider*>&, Collider*)
{

}
