//
// SFML host: owns the native window and drives the engine session loop.
//
#ifndef CBGE_2D_SFML_HOST_H
#define CBGE_2D_SFML_HOST_H

#include "Host/EngineHost.h"

class SfmlHost final : public EngineHost {
public:
    explicit SfmlHost(sf::Vector2u size, const sf::String& title);
    SfmlHost(const SfmlHost&) = delete;
    SfmlHost& operator=(const SfmlHost&) = delete;

    sf::RenderWindow& window();
    sf::RenderTarget& renderTarget() override;
    tgui::Gui* gui() override;
    void requestClose() override;

    void run(const EventHandler& handleEvent,
             const FrameBeginHandler& beginFrame,
             const UpdateHandler& update,
             const RenderHandler& render) override;

private:
    sf::RenderWindow mWindow;
    tgui::Gui mGui;
};

#endif // CBGE_2D_SFML_HOST_H
