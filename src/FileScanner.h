#ifndef FILESCANNER_H
#define FILESCANNER_H

#include <QObject>
#include <QStringList>

// Класс для сканирования папок на наличие аудиофайлов
class FileScanner : public QObject
{
    Q_OBJECT

public:
    explicit FileScanner(QObject *parent = nullptr);

    // Возвращает список путей к найденным аудиофайлам в папке
    QStringList scan(const QString &directoryPath) const;

    // Список поддерживаемых расширений файлов (*.mp3, *.wav, *.ogg)
    static QStringList supportedExtensions();
};

#endif // FILESCANNER_H
