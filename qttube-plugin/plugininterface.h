#pragma once
#include "pluginmetadata.h"
#include "providers/providerregistry.h"
#include "utils/filesystem.h"
#include <QCoreApplication>

namespace QtTubePlugin
{
    struct PluginInterface
    {
        virtual ~PluginInterface() = default;
        virtual void init() {}
        virtual void registerProviders(ProviderRegistry&) = 0;
    };

    static bool isPortableBuild()
    {
        static const bool result =
            QFile::exists(FS::joinPaths(QCoreApplication::applicationDirPath(), "portable.txt"));
        return result;
    }

    static bool isSelfContainedBuild()
    {
        static const bool result = isPortableBuild() ||
            QFile::exists(FS::joinPaths(QCoreApplication::applicationDirPath(), "selfcontained.txt"));
        return result;
    }
}

using QtTubePluginMetadataFunc = QtTubePlugin::PluginMetadata*(*)();
using QtTubePluginNewInstanceFunc = QtTubePlugin::PluginInterface*(*)();
using QtTubePluginTargetVersionFunc = const char*(*)();

#define DECLARE_QTTUBE_PLUGIN(PluginClass) \
    extern "C" \
    { \
        Q_DECL_EXPORT QtTubePlugin::PluginInterface* newInstance() { return new PluginClass; } \
        Q_DECL_EXPORT const char* targetVersion() { return QTTUBE_VERSION_NAME; } \
        Q_DECL_EXPORT const QtTubePlugin::PluginMetadata* metadata() \
        { \
            static const QtTubePlugin::PluginMetadata meta { \
                .name = PLUGIN_NAME, \
                .version = PLUGIN_VERSION, \
                .description = PLUGIN_DESCRIPTION, \
                .image = PLUGIN_IMAGE, \
                .author = PLUGIN_AUTHOR, \
                .url = PLUGIN_URL, \
                .channelUrlTemplate = PLUGIN_CHANNEL_URL_TEMPLATE, \
                .videoUrlTemplate = PLUGIN_VIDEO_URL_TEMPLATE \
            }; \
            return &meta; \
        } \
    }
