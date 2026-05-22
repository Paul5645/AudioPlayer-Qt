#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <QObject>
#include <QStringList>
#include <QVector>

// Управление списком воспроизведения и логикой переключения треков
class PlaylistManager : public QObject
{
    Q_OBJECT

public:
    // Режимы воспроизведения
    enum PlayMode {
        Sequential, // По порядку, остановка в конце
        RepeatOne,  // Повтор одного трека
        RepeatAll,  // Зацикливание всего плейлиста
        Shuffle     // Случайный порядок
    };
    Q_ENUM(PlayMode)

    explicit PlaylistManager(QObject *parent = nullptr);

    // Установка списка треков
    void setTracks(const QStringList &tracks);

    // Получение информации о плейлисте и текущем треке
    QString currentTrack() const;
    int currentIndex() const;
    int count() const;
    QStringList tracks() const;

    // Навигация
    QString next();
    QString previous();
    void setCurrentIndex(int index);

    // Управление режимом воспроизведения
    void setPlayMode(PlayMode mode);
    PlayMode playMode() const;

    // Хелпер для получения красивого имени файла (без пути и расширения)
    static QString trackDisplayName(const QString &filePath);

signals:
    void currentTrackChanged(int index, const QString &filePath);
    void playlistLoaded(const QStringList &trackNames);

private:
    QStringList m_tracks;        // Список путей к аудиофайлам
    int m_currentIndex = -1;     // Индекс текущего трека
    PlayMode m_playMode = Sequential; // Режим воспроизведения
};

#endif // PLAYLISTMANAGER_H
