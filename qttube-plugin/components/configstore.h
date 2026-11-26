#pragma once
#include "qttube-plugin/plugininfo.h"
#include <QSettings>
#include <QStandardPaths>

namespace QtTubePlugin
{
    class ConfigStore
    {
    public:
        virtual ~ConfigStore() = default;
        virtual void clear() { QSettings(configPath(), QSettings::IniFormat).clear(); }
        virtual void init() = 0;
        virtual void save() = 0;

        const QString& configPath() const { return m_configPath; }

        template<typename T, typename... Args>
            requires std::derived_from<T, ConfigStore> && std::constructible_from<T, Args...>
        static std::unique_ptr<T> create(const QString& pluginName, const QString& key, Args&&... args)
        {
            auto inst = std::make_unique<T>(std::forward<Args>(args)...);
            inst->m_configPath = resolveConfigPath(pluginName, key);
            return inst;
        }

        static QString resolveConfigPath(const QString& pluginName, const QString& key)
        {
            const QString appConfigLocation = QtTubePlugin::isPortableBuild()
                ? FS::joinPaths(QCoreApplication::applicationDirPath(), "config")
                : QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
            return FS::joinPaths(appConfigLocation, pluginName.toLower().replace(' ', '-'), key + ".ini");
        }
    protected:
        void setConfigPath(const QString& path) { m_configPath = path; }
        void setConfigPath(QString&& path) { m_configPath = std::move(path); }

        template<typename T> requires std::constructible_from<QVariant, T>
        static void readIntoList(QSettings& settings, QList<T>& list, const QString& prefix, const QString& key)
        {
            list.clear();
            int sz = settings.beginReadArray(prefix);
            for (int i = 0; i < sz; ++i)
            {
                settings.setArrayIndex(i);
                list.append(settings.value(key).value<T>());
            }
            settings.endArray();
        }

        template<typename T> requires std::constructible_from<QVariant, T>
        static void writeList(QSettings& settings, const QList<T>& list, const QString& prefix, const QString& key)
        {
            settings.beginWriteArray(prefix);
            for (int i = 0; i < list.size(); ++i)
            {
                settings.setArrayIndex(i);
                settings.setValue(key, list.at(i));
            }
            settings.endArray();
        }
    private:
        QString m_configPath;
    };
}
