#include "AudioService.h"
#include <QUrl>

AudioService::AudioService(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_audioOutput(new QAudioOutput(this))
{
    // Направляем звук в аудиовыход
    m_player->setAudioOutput(m_audioOutput);

    // Пробрасываем сигналы плеера наружу для связки с контроллером
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &AudioService::positionChanged);

    connect(m_player, &QMediaPlayer::durationChanged,
            this, &AudioService::durationChanged);

    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &AudioService::playbackStateChanged);

    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &AudioService::mediaStatusChanged);

    // Передаем ошибку в виде текстовой строки
    connect(m_player, &QMediaPlayer::errorOccurred,
            this, [this](QMediaPlayer::Error /*error*/, const QString &errorString) {
                emit this->errorOccurred(errorString);
            });
}

void AudioService::play()
{
    m_player->play();
}

void AudioService::pause()
{
    m_player->pause();
}

void AudioService::stop()
{
    m_player->stop();
}

void AudioService::setSource(const QString &filePath)
{
    m_player->setSource(QUrl::fromLocalFile(filePath));
}

void AudioService::setPosition(qint64 position)
{
    m_player->setPosition(position);
}

void AudioService::setVolume(float volume)
{
    m_audioOutput->setVolume(volume);
}

qint64 AudioService::position() const
{
    return m_player->position();
}

qint64 AudioService::duration() const
{
    return m_player->duration();
}

bool AudioService::isPlaying() const
{
    return m_player->playbackState() == QMediaPlayer::PlayingState;
}

QMediaPlayer::PlaybackState AudioService::playbackState() const
{
    return m_player->playbackState();
}
