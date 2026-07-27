#include "localcache.h"
#include "filesystem.h"
#include <QCryptographicHash>
#include <QDateTime>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QStandardPaths>

LocalCache* LocalCache::instance(const QByteArray& name)
{
    static QMutex instancesMutex;
    static std::unordered_map<QByteArray, std::unique_ptr<LocalCache>> instances;

    QMutexLocker locker(&instancesMutex);
    if (auto it = instances.find(name); it != instances.end())
        return it->second.get();

    std::unique_ptr<LocalCache> instance(new LocalCache(name)); // make_unique can't be used because ctor is private
    auto [it, _] = instances.emplace(instance->getName(), std::move(instance));
    return it->second.get();
}

LocalCache::LocalCache(const QByteArray& name)
    : directory(FS::joinPaths(QStandardPaths::writableLocation(QStandardPaths::CacheLocation), name)),
      name(name) {}

QString LocalCache::cachePath(const QByteArray& key) const
{
    return directory.filePath(key);
}

void LocalCache::clear()
{
    QWriteLocker locker(&lock);
    size = 0;
    insertCount = 0;
    directory.removeRecursively();
}

// make sure the caller has acquired a QWriteLock
void LocalCache::expire()
{
    std::multimap<QDateTime, QFileInfo> cacheItems;
    qint64 totalSize = 0;

    QDirIterator dirIter(directory.path(), QDir::Files | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    while (dirIter.hasNext())
    {
        dirIter.next();
        QFileInfo info = dirIter.fileInfo();
        totalSize += info.size();
        cacheItems.emplace(info.birthTime(), info);
    }

    qint64 goal = maxSize - maxSize / 10;
    for (const auto& [_, info] : cacheItems)
    {
        if (totalSize < goal)
            break;
        if (QFile::remove(info.filePath()))
            totalSize -= info.size();
    }

    size = totalSize;
}

QByteArray LocalCache::hash(const QByteArray& s)
{
    QCryptographicHash hash(QCryptographicHash::Sha1);
    hash.addData(s);
    const QByteArray h = QByteArray::number(*reinterpret_cast<const qlonglong*>(hash.result().constData()), 36);
    QByteArray p;
    p.reserve(h.length() + 2);
    p.append(h.at(0));
    p.append('/');
    p.append(h.at(1));
    p.append('/');
    p.append(h.mid(2));
    return p;
}

void LocalCache::insert(const QByteArray& key, const QByteArray& value)
{
    QWriteLocker locker(&lock);

    QString path = cachePath(key);
    QDir().mkpath(QFileInfo(path).absolutePath());

    QFile file(path);
    if (!file.open(QFile::WriteOnly))
    {
        qWarning() << "insert():" << path << file.errorString();
        return;
    }

    file.write(value);
    if (size > 0)
        size += value.size();

    // expire cache every n inserts
    if (maxSize > 0 && ++insertCount % 100 == 0 && (size == 0 || size > maxSize))
        expire();
}

// make sure the caller has acquired a QReadLock
bool LocalCache::isCached(const QString& path)
{
    QFileInfo info(path);
    return info.exists() &&
        (maxSeconds == 0 || info.birthTime().secsTo(QDateTime::currentDateTimeUtc()) < maxSeconds);
}

QByteArray LocalCache::possiblyStaleValue(const QByteArray& key)
{
    QReadLocker locker(&lock);
    if (QFile file(cachePath(key)); file.open(QFile::ReadOnly))
        return file.readAll();
    return {};
}

void LocalCache::setMaxSeconds(uint value)
{
    QWriteLocker locker(&lock);
    maxSeconds = value;
}

void LocalCache::setMaxSize(quint64 value)
{
    QWriteLocker locker(&lock);
    maxSize = value;
}

QByteArray LocalCache::value(const QByteArray& key)
{
    QReadLocker locker(&lock);

    QString path = cachePath(key);
    if (!isCached(path))
        return {};

    QFile file(path);
    if (!file.open(QFile::ReadOnly))
    {
        qWarning() << "value():" << file.fileName() << file.errorString();
        return {};
    }

    return file.readAll();
}
