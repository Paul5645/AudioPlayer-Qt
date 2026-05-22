#include "FileScanner.h"
#include "Constants.h"
#include <QDir>
#include <QFileInfo>

FileScanner::FileScanner(QObject *parent)
    : QObject(parent)
{
}

QStringList FileScanner::scan(const QString &directoryPath) const
{
    QStringList result;
    QDir dir(directoryPath);

    // Если папки нет, возвращаем пустой список
    if (!dir.exists()) {
        return result;
    }

    // Настраиваем фильтр по расширениям и сортировку по имени
    QStringList filters = supportedExtensions();
    dir.setNameFilters(filters);
    dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    dir.setSorting(QDir::Name | QDir::IgnoreCase);

    // Собираем абсолютные пути к файлам
    const QFileInfoList entries = dir.entryInfoList();
    for (const QFileInfo &fileInfo : entries) {
        result.append(fileInfo.absoluteFilePath());
    }

    return result;
}

QStringList FileScanner::supportedExtensions()
{
    return AppConstants::SUPPORTED_EXTENSIONS;
}
