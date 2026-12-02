//
// Created by Antonin Fruchet on 02/12/2026.
//

#ifndef COMPONENT_BASED_ARCH_SIGNAL_H
#define COMPONENT_BASED_ARCH_SIGNAL_H
#include <functional>
#include <vector>


template<typename... Args>
class Signal {
    template<typename EntityT>
    using MethodPtr = void(EntityT::*)(Args...);
    using Callback = std::function<void(Args...)>;

    std::vector<Callback> m_callbacks;

public:
    Signal()=default;

    template<typename EntityT>
    void connect(EntityT* instance, MethodPtr<EntityT> method);

    void emit(Args...) const;
};

// ==========================================

template <typename ... Args>
template <typename EntityT>
void Signal<Args...>::connect(EntityT* instance, MethodPtr<EntityT> method)
{
    m_callbacks.push_back([instance, method](Args... args) {
            (instance->*method)(args...);
    });
}

template <typename ... Args>
void Signal<Args...>::emit(Args... args) const
{
    for (const auto& callback : m_callbacks) {
        callback(args...);
    }
}



#endif //COMPONENT_BASED_ARCH_SIGNAL_H
