#pragma once
#include "qttube-plugin/components/configstore.h"
#include "settingswindow.h"

namespace QtTubePlugin
{
    struct SettingsStore : ConfigStore
    {
        virtual SettingsWindow* window() = 0;

        template<typename T, typename... Args>
            requires std::derived_from<T, SettingsStore> && std::constructible_from<T, Args...>
        static std::unique_ptr<T> create(const QString& pluginName, Args&&... args)
        {
            return ConfigStore::create<T>(pluginName, "settings", std::forward<Args>(args)...);
        }
    };
}
