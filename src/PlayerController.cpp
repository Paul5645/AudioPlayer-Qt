#include "PlayerController.h"
#include "FileScanner.h"
#include "Constants.h"
#include <QFile>

PlayerController::PlayerController(AudioService *audio, PlaylistManager *playlist, QObject *parent)
    : QObject(parent)
    , m_audio(audio)
    , m_playlist(playlist)
    , m_scanner(new FileScanner(this))
{
    // Сигналы от аудио-сервиса к интерфейсу

    // При изменении позиции/длительности шлем общий сигнал с обоими значениями
    connect(m_audio, &AudioService::positionChanged,
            this, [this](qint64 pos) {
                emit positionUpdated(pos, m_audio->duration());
            });

    connect(m_audio, &AudioService::durationChanged,
            this, [this](qint64 dur) {
                emit positionUpdated(m_audio->position(), dur);
            });

    // Изменение статуса проигрывания
    connect(m_audio, &AudioService::playbackStateChanged,
            this, [this](QMediaPlayer::PlaybackState state) {
                emit playbackStateUpdated(state == QMediaPlayer::PlayingState);
            });

    // Окончание трека
    connect(m_audio, &AudioService::mediaStatusChanged,
            this, &PlayerController::onMediaStatusChanged);

    // Ошибки воспроизведения
    connect(m_audio, &AudioService::errorOccurred,
            this, &PlayerController::onError);

    // Сигналы плейлиста
    connect(m_playlist, &PlaylistManager::playlistLoaded,
            this, &PlayerController::playlistUpdated);

    connect(m_playlist, &PlaylistManager::currentTrackChanged,
            this, [this](int index, const QString &filePath) {
                Q_UNUSED(filePath)
                emit currentIndexChanged(index);
            });
}

void PlayerController::openFolder(const QString &path)
{
    // Сканируем папку
    QStringList files = m_scanner->scan(path);

    if (files.isEmpty()) {
        emit errorMessage(AppConstants::UI::NO_FILES_ERROR);
        return;
    }

    // Передаем найденные файлы в плейлист
    m_playlist->setTracks(files);
}

void PlayerController::playPause()
{
    if (m_audio->isPlaying()) {
        m_audio->pause();
    } else {
        // Если трек не выбран, запускаем первый
        if (m_playlist->currentIndex() < 0 && m_playlist->count() > 0) {
            selectTrack(0);
            return;
        }
        m_audio->play();
    }
}

void PlayerController::stop()
{
    m_audio->stop();
}

void PlayerController::nextTrack()
{
    QString track = m_playlist->next();
    if (!track.isEmpty()) {
        loadAndPlay(track);
    }
}

void PlayerController::previousTrack()
{
    // Если трек играет дольше 3 секунд, перематываем в начало, иначе включаем прошлый трек
    if (m_audio->position() > AppConstants::REWIND_THRESHOLD_MS) {
        m_audio->setPosition(0);
        return;
    }

    QString track = m_playlist->previous();
    if (!track.isEmpty()) {
        loadAndPlay(track);
    }
}

void PlayerController::seekTo(qint64 position)
{
    m_audio->setPosition(position);
}

void PlayerController::setVolume(float volume)
{
    m_audio->setVolume(volume);
}

void PlayerController::setPlayMode(PlaylistManager::PlayMode mode)
{
    m_playlist->setPlayMode(mode);
}

void PlayerController::selectTrack(int index)
{
    m_playlist->setCurrentIndex(index);
    QString track = m_playlist->currentTrack();
    if (!track.isEmpty()) {
        loadAndPlay(track);
    }
}

void PlayerController::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        // Песня доиграла — включаем следующую
        nextTrack();
    }
}

void PlayerController::onError(const QString &errorString)
{
    QString trackName = PlaylistManager::trackDisplayName(m_playlist->currentTrack());
    emit errorMessage(
        AppConstants::UI::AUDIO_ERROR_FORMAT.arg(trackName, errorString)
    );

    // При ошибке пытаемся переключиться дальше
    nextTrack();
}

void PlayerController::loadAndPlay(const QString &filePath)
{
    // Если файла физически нет, выводим ошибку
    if (!QFile::exists(filePath)) {
        emit errorMessage(
            AppConstants::UI::FILE_NOT_FOUND_ERROR.arg(filePath)
        );
        return;
    }

    m_audio->setSource(filePath);
    m_audio->play();

    // Обновляем имя трека на экране
    QString displayName = PlaylistManager::trackDisplayName(filePath);
    emit trackInfoUpdated(displayName);
}
