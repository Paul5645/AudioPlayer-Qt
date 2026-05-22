#ifndef AUDIOSERVICE_H
#define AUDIOSERVICE_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>

// Класс для работы с аудио через QMediaPlayer (Qt 6)
class AudioService : public QObject
{
    Q_OBJECT

public:
    explicit AudioService(QObject *parent = nullptr);
    ~AudioService() override = default;

    // Управление воспроизведением
    void play();
    void pause();
    void stop();

    // Настройки воспроизведения
    void setSource(const QString &filePath);
    void setPosition(qint64 position);
    void setVolume(float volume);

    // Информационные методы
    qint64 position() const;
    qint64 duration() const;
    bool isPlaying() const;
    QMediaPlayer::PlaybackState playbackState() const;

signals:
    void positionChanged(qint64 position);
    void durationChanged(qint64 duration);
    void playbackStateChanged(QMediaPlayer::PlaybackState state);
    void mediaStatusChanged(QMediaPlayer::MediaStatus status);
    void errorOccurred(const QString &errorString);

private:
    QMediaPlayer *m_player;      // Медиаплеер Qt
    QAudioOutput *m_audioOutput; // Аудиовывод
};

#endif // AUDIOSERVICE_H
