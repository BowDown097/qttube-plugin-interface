#pragma once
#include <QDir>
#include <QReadWriteLock>

class LocalCache
{
public:
    // instance() is preferred
    explicit LocalCache(const QByteArray& name);

    static LocalCache* instance(const QByteArray& name);
    static QByteArray hash(const QByteArray& s);

    const QByteArray& getName() const { return name; }

    void setMaxSeconds(uint value);
    void setMaxSize(quint64 value);

    void clear();
    void insert(const QByteArray& key, const QByteArray& value);
    QByteArray possiblyStaleValue(const QByteArray& key);
    QByteArray value(const QByteArray& key);
private:
    QString cachePath(const QByteArray& key) const;
    void expire();
    bool isCached(const QString& path);

    QDir directory;
    uint insertCount = 0;
    uint maxSeconds = 86400 * 30;
    quint64 maxSize = 1024 * 1024 * 100;
    QReadWriteLock lock;
    QByteArray name;
    quint64 size = 0;
};
