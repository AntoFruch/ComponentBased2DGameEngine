#include "CBGE-2D/App.h"

#include <string>

#include "CBGE-2D/AppContext.h"
#include "CBGE-2D/Input/InputManager.h"
#include "TGUI/AllWidgets.hpp"

const sf::Time App::TimePerFrame = sf::seconds(1.f / 60.f);

App::App(const std::string& scenePath) {
  AppContext::instance()->scene_manager()->requestLoading(scenePath);
}

void App::run() {
  sf::Clock clock;
  sf::Time timeSinceLastUpdate = sf::Time::Zero;
  mWindow.setVerticalSyncEnabled(true);
  while (mWindow.isOpen()) {
    sf::Time elapsedTime = clock.restart();
    timeSinceLastUpdate += elapsedTime;
    while (timeSinceLastUpdate > TimePerFrame) {
      timeSinceLastUpdate -= TimePerFrame;

      processEvents();
      update(TimePerFrame);
    }

    render();
  }
}

void App::processEvents() {
  AppContext::instance()->input_manager()->beginFrame();
  
  while (const std::optional event = mWindow.pollEvent()) {
    if (event->is<sf::Event::Closed>()) {
      mWindow.close();
    }
    if (const auto& resized = event->getIf<sf::Event::Resized>()) {
      AppContext::instance()->render_manager()->handleResize(resized->size);
    }
    AppContext::instance()->input_manager()->processEvents(event);
  }
}

void App::update(const sf::Time elapsedTime) {
  AppContext::instance()->scene_manager()->Update(elapsedTime);
}

void App::render() {
  AppContext::instance()->render_manager()->renderAll();
  //AppContext::instance()->collisions_manager()->debugDraw(mWindow);
  mWindow.display();
}
