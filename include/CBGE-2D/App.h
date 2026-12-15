//
// Created by Antonin Fruchet on 25/05/2026.
//

#ifndef COMPONENT_BASED_ARCH_GAME_H
#define COMPONENT_BASED_ARCH_GAME_H
#include "AppContext.h"
#include "Host/EngineHost.h"

#include <memory>


class App {
public:
    explicit App(EngineHost& host, const std::string& scenePath);
    ~App() = default;
    App(const App &) = delete;
    App &operator=(const App &) = delete;

    void run();

private:

    void processEvent(const sf::Event& event);
    void beginFrame();
    void update(sf::Time elapsedTime);
    void render();

    EngineHost& mHost;
    tgui::Gui mGui;
    AppContext mCtx;
};



#endif //COMPONENT_BASED_ARCH_GAME_H
