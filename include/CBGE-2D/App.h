//
// Created by Antonin Fruchet on 25/05/2026.
//

#ifndef COMPONENT_BASED_ARCH_GAME_H
#define COMPONENT_BASED_ARCH_GAME_H
#include "AppContext.h"
#include "TGUI/Backend/SFML-Graphics.hpp"


class App {
public:
    explicit  App(const std::string& scenePath);
    ~App() = default;
    App(const App &) = delete;
    App &operator=(const App &) = delete;

    void run();

    static constexpr int W_WIDTH{1560};
    static constexpr int W_HEIGHT{900};

private:

    void processEvents();
    void update(sf::Time elapsedTime);
    void render();

    static const sf::Time TimePerFrame;

    sf::RenderWindow mWindow{sf::VideoMode({W_WIDTH, W_HEIGHT}), "SFML Application"};
    tgui::Gui gui{mWindow};
    AppContext mCtx{mWindow, &gui, [this] { mWindow.close(); }}; //Raii Pattern
};



#endif //COMPONENT_BASED_ARCH_GAME_H
