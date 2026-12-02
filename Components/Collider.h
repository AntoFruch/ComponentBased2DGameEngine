//
// Created by Antonin Fruchet on 01/06/2026.
//

#ifndef COMPONENT_BASED_ARCH_COLLIDER_H
#define COMPONENT_BASED_ARCH_COLLIDER_H
#include "ComponentBase.h"
#include "Scene/ComponentFactory.h"
#include "SFML/Graphics.hpp"
#include <array>
#include <functional>
#include <unordered_set>

#include "Signal.h"

class Collider;
using TriggerSignal = Signal<std::vector<Collider*>>;

class Collider : public ComponentBase<Collider> {
    sf::RectangleShape hitbox;
    sf::Vector2f localPos;

    /**
     * true : type trigger ( no solid collisions)
     * false: type solid ( solid collisions)
     */
    const bool trigger;

    /**
     * @brief Signal emitted when a trigger collider is hit by one or multiple other colliders.
     * @param hits vector of pointers of hit targets
     * @param self pointer to the trigger
     */
    TriggerSignal triggerSignalEnter;
    TriggerSignal triggerSignalStay;
    TriggerSignal triggerSignalExit;
    std::unordered_set<Collider*> previousColliders;

public:
    Collider(const sf::Vector2f& pos, const sf::Vector2f& dimensions, bool trigger);
    ~Collider() override;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;

    void setPosition(sf::Vector2f);
    void setSize(sf::Vector2f);
    sf::Vector2f getPosition();
    sf::Vector2f getSize();

    [[nodiscard]] bool isTrigger() const;

    [[nodiscard]] TriggerSignal& getTriggerSignal();
    [[nodiscard]] TriggerSignal& getTriggerEnterSignal();
    [[nodiscard]] TriggerSignal& getTriggerStaySignal();
    [[nodiscard]] TriggerSignal& getTriggerExitSignal();

private:
    friend class CollisionsManager;

    void move(sf::Vector2f delta);
    void syncWithTransform();

    sf::FloatRect getBounds() const;
    std::array<sf::Vector2f, 4> getWorldCorners() const;
    bool intersects(const Collider& other) const;

    void debugDraw(sf::RenderWindow& window);

    static inline bool s_registered = ComponentFactory::Register("Collider", {
        {"x", "0"},
        {"y", "0"},
        {"trigger", "false"}
    }, [](ComponentFactory::AttributeMap attr) -> std::unique_ptr<Component> {
        return std::make_unique<Collider>(
            sf::Vector2f{
                std::stof(attr.at("x")),
                std::stof(attr.at("y")),
            },
            sf::Vector2f{
                std::stof(attr.at("width")),
                std::stof(attr.at("height")),
            },
            attr.at("trigger") == "true"
        );
    });
};

#endif //COMPONENT_BASED_ARCH_COLLIDER_H
