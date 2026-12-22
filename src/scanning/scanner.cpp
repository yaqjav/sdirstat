#include "scanner.h"
#include <QDirListing>
#include <QStorageInfo>
#include <QList>
#include <QPromise>

void scanFolder(QPromise<ScanResult>& promise, const QString& path)
{
    using F = QDirListing::IteratorFlag;
    QDirListing entries(path, F::FilesOnly | F::IncludeHidden | F::Recursive);

    qint64 fileCount = 0, totalSizeb = 0;

    for (const auto& entry : entries)
    {
        if (promise.isCanceled()) return;
        totalSizeb += entry.size();
        fileCount++;
    }

    promise.addResult(ScanResult{.fileCount = fileCount, .totalBytes = totalSizeb});
}

QList<DiskInfo> listDisks()
{
    QList<DiskInfo> disks;
    for (const QStorageInfo& storage : QStorageInfo::mountedVolumes())
    {
        if (storage.isValid() && storage.isReady())
        {
            DiskInfo foundDisk = {
                .name = storage.rootPath(),
                .totalBytes = storage.bytesTotal(),
                .usedBytes = storage.bytesTotal() - storage.bytesAvailable()
            };
            disks.append(foundDisk);
        }
    }
    return disks;
}

