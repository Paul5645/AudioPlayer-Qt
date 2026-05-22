#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include <QObject>
#include "AudioService.h"
#include "PlaylistManager.h"
#include "FileScanner.h"

// Контроллер для связи интерфейса и сервисов воспроизведения
class PlayerController : public QObject
{
    Q_OBJECT

public:
    PlayerController(AudioService *audio, PlaylistManager *playlist, QObject *parent = nullptr);

public slots:
    // Действия пользователя
    void openFolder(const QString &path);
    void playPause();
    void stop();
    void nextTrack();
    void previousTrack();
    void seekTo(qint64 position);
    void setVolume(float volume);
    void setPlayMode(PlaylistManager::PlayMode mode);
    void selectTrack(int index);

signals:
    // Сигналы для обновления интерфейса
    void trackInfoUpdated(const QString &trackName);
    void positionUpdated(qint64 position, qint64 duration);
    void playbackStateUpdated(bool isPlaying);
    void playlistUpdated(const QStringList &trackNames);
    void currentIndexChanged(int index);
    void errorMessage(const QString &message);

private slots:
    // Внутренние обработчики событий от плеера
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onError(const QString &errorString);

private:
    void loadAndPlay(const QString &filePath);

    AudioService *m_audio;         // Сервис проигрывания
    PlaylistManager *m_playlist;   // Список треков
    FileScanner *m_scanner;        // Сканер папок
};

#endif // PLAYERCONTROLLER_H
