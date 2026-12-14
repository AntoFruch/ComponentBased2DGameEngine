#include "CBGE-2D/Host/SfmlHost.h"

SfmlHost::SfmlHost(const sf::Vector2u size, const sf::String& title)
    : mWindow(sf::VideoMode(size), title), mGui(mWindow)
{}

sf::RenderWindow& SfmlHost::window()
{
    return mWindow;
}

sf::RenderTarget& SfmlHost::renderTarget()
{
    return mWindow;
}

tgui::Gui* SfmlHost::gui()
{
    return &mGui;
}

void SfmlHost::requestClose()
{
    mWindow.close();
}

void SfmlHost::run(const EventHandler& handleEvent,
                   const FrameBeginHandler& beginFrame,
                   const UpdateHandler& update,
                   const RenderHandler& render)
{
    constexpr sf::Time fixedTimeStep = sf::seconds(1.f / 60.f);

    sf::Clock clock;
    sf::Time timeSinceLastUpdate = sf::Time::Zero;
    mWindow.setVerticalSyncEnabled(true);

    while (mWindow.isOpen())
    {
        timeSinceLastUpdate += clock.restart();

        if (beginFrame) beginFrame();
        while (const std::optional event = mWindow.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                mWindow.close();
                break;
            }

            if (handleEvent) handleEvent(*event);
        }

        while (timeSinceLastUpdate >= fixedTimeStep && mWindow.isOpen())
        {
            timeSinceLastUpdate -= fixedTimeStep;
            if (update) update(fixedTimeStep);
        }

        if (mWindow.isOpen())
        {
            if (render) render(mWindow);
            mWindow.display();
        }
    }
}
