#pragma once
#include "providerbase.h"
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace QtTubePlugin
{
    class ProviderRegistry
    {
    public:
        template<std::derived_from<ProviderBase> T>
        void add(T* provider)
        {
            m_providers[typeid(typename T::provider_type)] = provider;
        }

        template<std::derived_from<ProviderBase> T>
        bool contains()
        {
            return m_providers.contains(typeid(typename T::provider_type));
        }

        template<std::derived_from<ProviderBase> T, typename... Args>
        T& emplace(Args&&... args)
        {
            auto& inst = m_owned.emplace_back(std::make_unique<T>(std::forward<Args>(args)...));
            m_providers[typeid(typename T::provider_type)] = inst.get();
            return static_cast<T&>(*inst);
        }

        template<std::derived_from<ProviderBase> T>
        T* get() const
        {
            if (auto it = m_providers.find(typeid(typename T::provider_type)); it != m_providers.end())
                return static_cast<T*>(it->second);
            return nullptr;
        }
    private:
        std::unordered_map<std::type_index, ProviderBase*> m_providers;
        std::vector<std::unique_ptr<ProviderBase>> m_owned;
    };
}