//
// Created by Antonin Fruchet on 03/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_UIDOCUMENTBASE_H
#define COMPONENT_BASED_ARCH_UIDOCUMENTBASE_H
#include "Components/UIDocument.h"

template <typename Derived>
class UIDocumentBase : public UIDocument {
public:
    std::unique_ptr<Component> clone() const override
    {
        return std::make_unique<Derived>(static_cast<const Derived&>(*this));
    }
};

#endif //COMPONENT_BASED_ARCH_UIDOCUMENTBASE_H
