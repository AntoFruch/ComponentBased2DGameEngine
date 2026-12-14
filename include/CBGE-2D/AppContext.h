//
// Created by Antonin Fruchet on 15/11/2026.
//

#ifndef COMPONENT_BASED_ARCH_GAMECONTEXT_H
#define COMPONENT_BASED_ARCH_GAMECONTEXT_H
#include <memory>
#include <functional>

#include "Animation/AnimatorTreeManager.h"
#include "Collisions/CollisionsManager.h"
#include "Input/InputManager.h"
#include "Rendering/ResourceManager.h"
#include "Rendering/RenderManager.h"
#include "Scene/SceneManager.h"

class AppContext {
    std::unique_ptr<InputManager> inputManager;
    std::unique_ptr<RenderManager> renderManager;
    std::unique_ptr<CollisionsManager> collisionsManager;
    std::unique_ptr<ResourceManager> resourceManager;
    std::unique_ptr<AnimatorTreeManager> animatorTreeManager;
    std::unique_ptr<SceneManager> sceneManager;

    std::unique_ptr<Parser> parser;

    sf::RenderTarget& target;
    std::function<void()> closeWindow;
    tgui::Gui* gui{nullptr};


    friend class App;
    static AppContext* self;
    AppContext(sf::RenderTarget& target, tgui::Gui* gui, std::function<void()> closeWindow);
public:
    AppContext(AppContext&) = delete;
    void operator=(const AppContext&) = delete;

    static AppContext* instance();

    [[nodiscard]] SceneManager* scene_manager() const;
    [[nodiscard]] InputManager* input_manager() const;
    [[nodiscard]] RenderManager* render_manager() const;
    [[nodiscard]] ResourceManager* resource_manager() const;
    [[nodiscard]] AnimatorTreeManager* animator_tree_manager() const;
    [[nodiscard]] CollisionsManager* collisions_manager() const;
    [[nodiscard]] sf::RenderTarget* getTarget() const;
    void requestWindowClose() const;

    [[nodiscard]] tgui::Gui* getGui() const;
};



#endif //COMPONENT_BASED_ARCH_GAMECONTEXT_H
