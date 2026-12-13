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

    std::unordered_map<int, Callback> m_callbacks;

public:
    Signal()=default;

    template<typename EntityT>
    int connect(EntityT* instance, MethodPtr<EntityT> method);
    void disconnect(int connectionId);

    void emit(Args...) const;
};

// ==========================================

template <typename ... Args>
template <typename EntityT>
int Signal<Args...>::connect(EntityT* instance, MethodPtr<EntityT> method)
{
    m_callbacks.try_emplace(m_callbacks.size(), [instance, method](Args... args) {
            (instance->*method)(args...);
    });
    return m_callbacks.size();
}

template <typename... Args>
void Signal<Args...>::disconnect(int connectionId)
{
    m_callbacks.erase(connectionId);
}

template <typename ... Args>
void Signal<Args...>::emit(Args... args) const
{
    for (const auto& [id, callback] : m_callbacks) {
        callback(args...);
    }
}



#endif //COMPONENT_BASED_ARCH_SIGNAL_H
