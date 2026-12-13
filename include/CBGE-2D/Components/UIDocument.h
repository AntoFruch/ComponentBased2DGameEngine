//
// Created by Antonin Fruchet on 09/06/2026.
//

#ifndef COMPONENT_BASED_ARCH_UIDOCUMENT_H
#define COMPONENT_BASED_ARCH_UIDOCUMENT_H

#include "Components/ComponentFactory.h"
#include "TGUI/Backend/SFML-Graphics.hpp"

class UIDocument : public Component {
    tgui::Gui* gui;

protected:
    bool hidden{false};
    std::vector<tgui::Widget::Ptr> elements;

public:
    UIDocument()=default;
    ~UIDocument() override;
    void Start() override;
    void Update(const sf::Time& elapsedTime) override;
    void addElement(const tgui::Widget::Ptr& widget, const std::string& name);

    void virtual hide();
    void virtual show();

    void moveToBack();
    void moveToFront();
};



#endif //COMPONENT_BASED_ARCH_UIDOCUMENT_H
