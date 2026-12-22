#pragma once

#include <QString>
#include <QPromise>

struct ScanResult {
    qint64 fileCount = 0;
    qint64 totalBytes = 0;
};

struct DiskInfo
{
    QString name;
    qint64 totalBytes = 0;
    qint64 usedBytes = 0;
};

void scanFolder(QPromise<ScanResult>& promise, const QString& path);
QList<DiskInfo> listDisks();
