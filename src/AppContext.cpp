//
// Created by Antonin Fruchet on 15/11/2026.
//

#include "CBGE-2D/AppContext.h"

#include "CBGE-2D/Parsing/ParserDispatcher.h"

AppContext* AppContext::self = nullptr;

AppContext::AppContext(sf::RenderTarget& target, tgui::Gui* gui, std::function<void()> closeWindow)
: target(target), closeWindow(std::move(closeWindow)), gui(gui)
{
    self = this;

    self->parser = std::make_unique<ParserDispatcher>();

    // FIXME: constructor parameters here can all be moved to a config file,
    // and the config file path can be passed as a parameter
    self->sceneManager = std::make_unique<SceneManager>(
        parser.get());

    self->renderManager = std::make_unique<RenderManager>(
        target, gui, 480.f
        );

    self->inputManager = std::make_unique<InputManager>(
        parser->parseInputAction("resources/config/input-config.xml")
        );

    self->collisionsManager = std::make_unique<CollisionsManager>();

    self->resourceManager = std::make_unique<ResourceManager>();

    self->animatorTreeManager = std::make_unique<AnimatorTreeManager>(
        parser.get()
        );
}

AppContext* AppContext::instance()
{
    return self;
}

SceneManager* AppContext::scene_manager() const
{
    return sceneManager.get();
}

InputManager* AppContext::input_manager() const
{
    return inputManager.get();
}

RenderManager* AppContext::render_manager() const
{
    return renderManager.get();
}

ResourceManager* AppContext::resource_manager() const
{
    return resourceManager.get();
}
AnimatorTreeManager* AppContext::animator_tree_manager() const
{
    return animatorTreeManager.get();
}
CollisionsManager* AppContext::collisions_manager() const
{
    return collisionsManager.get();
}
sf::RenderTarget* AppContext::getTarget() const
{
    return &target;
}

void AppContext::requestWindowClose() const
{
    if (closeWindow) closeWindow();
}

tgui::Gui* AppContext::getGui() const
{
    return gui;
}
