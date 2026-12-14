#ifndef CBGE_2D_ENGINE_HOST_H
#define CBGE_2D_ENGINE_HOST_H

#include <functional>

#include "SFML/Graphics.hpp"
#include "TGUI/Backend/SFML-Graphics.hpp"

/** Platform/application boundary used by the engine runtime. */
class EngineHost {
public:
    using EventHandler = std::function<void(const sf::Event&)>;
    using FrameBeginHandler = std::function<void()>;
    using UpdateHandler = std::function<void(sf::Time)>;
    using RenderHandler = std::function<void(sf::RenderTarget&)>;

    virtual ~EngineHost() = default;
    virtual sf::RenderTarget& renderTarget() = 0;
    virtual tgui::Gui* gui() = 0;
    virtual void requestClose() = 0;
    virtual void run(const EventHandler& handleEvent,
                     const FrameBeginHandler& beginFrame,
                     const UpdateHandler& update,
                     const RenderHandler& render) = 0;
};

#endif // CBGE_2D_ENGINE_HOST_H
