#pragma once
#include "qttube-plugin/components/configstore.h"
#include "settingswindow.h"

namespace QtTubePlugin
{
    struct SettingsStore : ConfigStore
    {
        virtual SettingsWindow* window() = 0;

        template<typename T> requires std::derived_from<T, SettingsStore>
        static std::unique_ptr<T> create(const QString& plugin, bool portable)
        {
            return ConfigStore::create<T>(plugin, "settings", portable);
        }
    };
}
