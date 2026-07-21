#pragma once
#include "providerbase.h"
#include "qttube-plugin/components/auth/authstore.h"
#include "qttube-plugin/components/player/player.h"
#include "qttube-plugin/components/replytypes/replytypes.h"
#include "qttube-plugin/components/settings/settingsstore.h"

#define _QTTUBE_STORE_BODY(StoreClass, UserClass) \
    static std::unique_ptr<UserClass> p = QtTubePlugin::StoreClass::create<UserClass>(\
        PLUGIN_NAME, QtTubePlugin::isPortableBuild()); \
    return p.get(); \

#define QTTUBE_GETAUTHSTORE_IMPL(AuthClass) \
    _QTTUBE_STORE_BODY(AuthStoreBase, AuthClass)

#define QTTUBE_GETSETTINGSSTORE_IMPL(SettingsClass) \
    _QTTUBE_STORE_BODY(SettingsStore, SettingsClass)

namespace QtTubePlugin
{
    struct AuthenticationProvider : ProviderBase
    {
        using provider_type = AuthenticationProvider;
        virtual AccountReply* getActiveAccount() = 0;
        virtual AuthStoreBase* getAuthStore() = 0;
    };

    struct ChannelProvider : ProviderBase
    {
        using provider_type = ChannelProvider;
        virtual ChannelReply* getChannel(
            const QString& channelId, const std::any& tabData, const std::any& continuationData) = 0;
    };

    struct ChannelSubscriptionProvider : ProviderBase
    {
        using provider_type = ChannelSubscriptionProvider;
        virtual Reply<void>* setNotificationPreference(
            const QString& channelId, const std::any& data) { return nullptr; }
        virtual Reply<void>* subscribe(const QString& channelId, const std::any& data) = 0;
        virtual Reply<void>* unsubscribe(const QString& channelId, const std::any& data) = 0;
    };

    struct HistoryProvider : ProviderBase
    {
        using provider_type = HistoryProvider;
        virtual BrowseReply* getHistory(const QString& query, const std::any& continuationData) = 0;
    };

    struct HomeProvider : ProviderBase
    {
        using provider_type = HomeProvider;
        virtual BrowseReply* getHome(const std::any& continuationData) = 0;
    };

    struct LiveChatProvider : ProviderBase
    {
        using provider_type = LiveChatProvider;
        virtual LiveChatReply* getChat(const std::any& data) = 0;
        virtual LiveChatReplayReply* getChatReplay(const std::any& data, qint64 videoOffsetMs) { return nullptr; }
        virtual Reply<void>* sendMessage(const QString& text) { return nullptr; }
    };

    struct NotificationsProvider : ProviderBase
    {
        using provider_type = NotificationsProvider;
        virtual NotificationsReply* getNotifications(const std::any& continuationData) = 0;
    };

    struct SearchProvider : ProviderBase
    {
        using provider_type = SearchProvider;

        // mapped as category -> index in searchFilters()
        virtual BrowseReply* getSearch(
            const QString& query,
            const std::unordered_map<QString, int>& activeFilters,
            const std::any& continuationData) = 0;

        // mapped as category -> list of filters
        virtual std::vector<std::pair<QString, QStringList>> searchFilters() { return {}; }

        virtual ResolveUrlReply* resolveUrlOrID(const QString& in) = 0;
    };

    struct SettingsProvider : ProviderBase
    {
        using provider_type = SettingsProvider;
        virtual SettingsStore* getSettingsStore() = 0;
    };

    struct SubFeedProvider : ProviderBase
    {
        using provider_type = SubFeedProvider;
        virtual BrowseReply* getSubFeed(const std::any& continuationData) = 0;
    };

    struct TrendingProvider : ProviderBase
    {
        using provider_type = TrendingProvider;
        virtual BrowseReply* getTrending(const std::any& continuationData) = 0;
    };

    struct WatchProvider : ProviderBase
    {
        using provider_type = WatchProvider;
        virtual RecommendedReply* continueRecommended(
            const QString& videoId, const std::any& continuationData) { return nullptr; }
        virtual Player* createPlayer(PlayerSettings* settings, QWidget* parent) = 0;
        virtual VideoReply* getVideo(const QString& videoId) = 0;
        virtual Reply<void>* rate(
            const QString& videoId, bool like, bool removing, const std::any& data) { return nullptr; }
    };
}