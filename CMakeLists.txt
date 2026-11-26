cmake_minimum_required(VERSION 3.23)

# Project setup
project(
    qttube-plugin-interface
    VERSION 1.3
    DESCRIPTION "An interface for developing plugins for QtTube."
    HOMEPAGE_URL "https://github.com/BowDown097/qttube-plugin-interface"
    LANGUAGES CXX
)

option(QTTUBE_BUNDLE_HTML_PARSER "Bundle the HtmlParser library" ON)
option(QTTUBE_ENABLE_WEB_COMPONENTS "Enable usage of WebEngine-based components" ON)

# Target setup
add_library(QtTube-PluginInterface STATIC)

set_target_properties(QtTube-PluginInterface PROPERTIES
    AUTOMOC ON
    AUTORCC ON
    AUTOUIC ON
    POSITION_INDEPENDENT_CODE ON
)

target_compile_features(QtTube-PluginInterface PUBLIC cxx_std_20)

target_compile_definitions(QtTube-PluginInterface PUBLIC
    QTTUBE_VERSION_NAME="${PROJECT_VERSION}"
)

# Sources
target_sources(QtTube-PluginInterface
    PRIVATE
        qttube-plugin/components/auth/authstore.cpp
        qttube-plugin/components/player/fullscreennotification.cpp
        qttube-plugin/components/settings/settingswindow.cpp
        qttube-plugin/utils/httprequest.cpp
        qttube-plugin/utils/localcache.cpp
    PUBLIC
        FILE_SET HEADERS FILES
            qttube-plugin/pluginfwd.h
            qttube-plugin/plugininfo.h
            qttube-plugin/plugininterface.h
            qttube-plugin/pluginmetadata.h
            qttube-plugin/components/configstore.h
            qttube-plugin/components/reply.h
            qttube-plugin/components/auth/authroutine.h
            qttube-plugin/components/auth/authstore.h
            qttube-plugin/components/player/fullscreennotification.h
            qttube-plugin/components/player/player.h
            qttube-plugin/components/replytypes/channeldata.h
            qttube-plugin/components/replytypes/initialaccountdata.h
            qttube-plugin/components/replytypes/recommendeddata.h
            qttube-plugin/components/replytypes/replytypes.h
            qttube-plugin/components/replytypes/resolveurldata.h
            qttube-plugin/components/replytypes/simpledatatypes.h
            qttube-plugin/components/replytypes/videodata.h
            qttube-plugin/components/settings/playersettings.h
            qttube-plugin/components/settings/settingsstore.h
            qttube-plugin/components/settings/settingswindow.h
            qttube-plugin/objects/badge.h
            qttube-plugin/objects/channel.h
            qttube-plugin/objects/emoji.h
            qttube-plugin/objects/notification.h
            qttube-plugin/objects/shelf.h
            qttube-plugin/objects/video.h
            qttube-plugin/objects/livechat/livechat.h
            qttube-plugin/objects/livechat/livechatbase.h
            qttube-plugin/objects/livechat/livechatreplay.h
            qttube-plugin/objects/livechat/items/giftredemptionmessage.h
            qttube-plugin/objects/livechat/items/paidmessage.h
            qttube-plugin/objects/livechat/items/specialmessage.h
            qttube-plugin/objects/livechat/items/textmessage.h
            qttube-plugin/providers/providerbase.h
            qttube-plugin/providers/providerregistry.h
            qttube-plugin/providers/providertypes.h
            qttube-plugin/utils/filesystem.h
            qttube-plugin/utils/httprequest.h
            qttube-plugin/utils/localcache.h
            qttube-plugin/utils/replyutils.h
)

# Libraries and include directories
## Qt
find_package(Qt6 REQUIRED COMPONENTS Network Widgets)
target_link_libraries(QtTube-PluginInterface PUBLIC Qt::Network Qt::Widgets)
## Verdigris
target_include_directories(QtTube-PluginInterface PUBLIC verdigris/src)
## HtmlParser
if(QTTUBE_BUNDLE_HTML_PARSER)
    include(FetchContent)
    FetchContent_Declare(
        HtmlParser
        GIT_REPOSITORY https://github.com/JustCabbage/HtmlParser.git
        GIT_TAG master
    )

    option(HTMLPARSER_BUILD_TESTS "Build tests" OFF)
    option(HTMLPARSER_BUILD_BENCHMARKS "Build benchmarks" OFF)
    option(HTMLPARSER_BUILD_EXAMPLES "Build examples" OFF)
    FetchContent_MakeAvailable(HtmlParser)

    target_link_libraries(QtTube-PluginInterface PUBLIC HtmlParser)
endif()
## Qt web components
if(QTTUBE_ENABLE_WEB_COMPONENTS)
    find_package(Qt6 REQUIRED COMPONENTS WebEngineWidgets)
    target_link_libraries(QtTube-PluginInterface PUBLIC Qt::WebEngineWidgets)
    target_sources(QtTube-PluginInterface
        PRIVATE
            qttube-plugin/components/auth/webauthroutine.cpp
            qttube-plugin/components/player/webplayer.cpp
        PUBLIC
            FILE_SET HEADERS FILES
                qttube-plugin/components/auth/webauthroutine.h
                qttube-plugin/components/player/webplayer.h
    )
endif()

# Alias
add_library(QtTube::PluginInterface ALIAS QtTube-PluginInterface)
