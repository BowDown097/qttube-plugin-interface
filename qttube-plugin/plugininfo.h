#pragma once
#include "utils/filesystem.h"
#include <QCoreApplication>

namespace QtTubePlugin
{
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