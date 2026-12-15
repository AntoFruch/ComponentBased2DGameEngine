#include "CBGE-2D/App.h"

#include <string>

#include "CBGE-2D/AppContext.h"
#include "CBGE-2D/Host/SfmlHost.h"
#include "CBGE-2D/Input/InputManager.h"

App::App(EngineHost& host, const std::string& scenePath)
    : mHost(host),
      mGui(mHost.renderTarget()),
      mCtx(mHost.renderTarget(), &mGui, [this] { mHost.requestClose(); })
{
  AppContext::instance()->scene_manager()->requestLoading(scenePath);
}

void App::run() {
  mHost.run(
      [this](const sf::Event& event) { processEvent(event); },
      [this] { beginFrame(); },
      [this](sf::Time elapsedTime) { update(elapsedTime); },
      [this](sf::RenderTarget&) { render(); });
}

void App::processEvent(const sf::Event& event) {
  if (const auto* resized = event.getIf<sf::Event::Resized>()) {
    AppContext::instance()->render_manager()->handleResize(resized->size);
  }
  AppContext::instance()->input_manager()->processEvents(event);
}

void App::beginFrame() {
  AppContext::instance()->input_manager()->beginFrame();
}

void App::update(const sf::Time elapsedTime) {
  AppContext::instance()->scene_manager()->Update(elapsedTime);
}

void App::render() {
  AppContext::instance()->render_manager()->renderAll();
  //AppContext::instance()->collisions_manager()->debugDraw(*AppContext::instance()->getTarget());
}
