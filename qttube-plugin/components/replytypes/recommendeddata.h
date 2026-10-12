#pragma once
#include "qttube-plugin/objects/video.h"
#include <any>

namespace QtTubePlugin
{
    struct RecommendedData
    {
        std::any nextContinuation;
        QList<Video> videos;
    };
}
