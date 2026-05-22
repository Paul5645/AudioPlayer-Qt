#include "PlaylistManager.h"
#include <QFileInfo>
#include <QRandomGenerator>

PlaylistManager::PlaylistManager(QObject *parent)
    : QObject(parent)
{
}

void PlaylistManager::setTracks(const QStringList &tracks)
{
    m_tracks = tracks;
    m_currentIndex = -1;

    // Формируем список отображаемых имён
    QStringList displayNames;
    displayNames.reserve(tracks.size());
    for (const QString &path : tracks) {
        displayNames.append(trackDisplayName(path));
    }

    emit playlistLoaded(displayNames);
}

QString PlaylistManager::currentTrack() const
{
    if (m_currentIndex >= 0 && m_currentIndex < m_tracks.size()) {
        return m_tracks.at(m_currentIndex);
    }
    return {};
}

int PlaylistManager::currentIndex() const
{
    return m_currentIndex;
}

int PlaylistManager::count() const
{
    return m_tracks.size();
}

QStringList PlaylistManager::tracks() const
{
    return m_tracks;
}

QString PlaylistManager::next()
{
    if (m_tracks.isEmpty()) {
        return {};
    }

    switch (m_playMode) {
    case RepeatOne:
        // Повторяем тот же трек (индекс не меняется)
        break;

    case Shuffle: {
        // Случайный трек (но не текущий, если треков больше одного)
        if (m_tracks.size() > 1) {
            int newIndex;
            do {
                newIndex = QRandomGenerator::global()->bounded(m_tracks.size());
            } while (newIndex == m_currentIndex);
            m_currentIndex = newIndex;
        }
        break;
    }

    case RepeatAll:
        // Переход по кругу к началу
        m_currentIndex = (m_currentIndex + 1) % m_tracks.size();
        break;

    case Sequential:
    default:
        // Обычный порядок — останавливаемся в конце
        if (m_currentIndex + 1 < m_tracks.size()) {
            m_currentIndex++;
        } else {
            // Конец плейлиста
            return {};
        }
        break;
    }

    const QString track = currentTrack();
    emit currentTrackChanged(m_currentIndex, track);
    return track;
}

QString PlaylistManager::previous()
{
    if (m_tracks.isEmpty()) {
        return {};
    }

    if (m_playMode == Shuffle) {
        // В случайном режиме прыгаем на случайный трек
        if (m_tracks.size() > 1) {
            int newIndex;
            do {
                newIndex = QRandomGenerator::global()->bounded(m_tracks.size());
            } while (newIndex == m_currentIndex);
            m_currentIndex = newIndex;
        }
    } else {
        // Обычный переход назад с зацикливанием в конец
        if (m_currentIndex > 0) {
            m_currentIndex--;
        } else {
            m_currentIndex = m_tracks.size() - 1;
        }
    }

    const QString track = currentTrack();
    emit currentTrackChanged(m_currentIndex, track);
    return track;
}

void PlaylistManager::setCurrentIndex(int index)
{
    if (index >= 0 && index < m_tracks.size()) {
        m_currentIndex = index;
        emit currentTrackChanged(m_currentIndex, m_tracks.at(m_currentIndex));
    }
}

void PlaylistManager::setPlayMode(PlayMode mode)
{
    m_playMode = mode;
}

PlaylistManager::PlayMode PlaylistManager::playMode() const
{
    return m_playMode;
}

QString PlaylistManager::trackDisplayName(const QString &filePath)
{
    QFileInfo info(filePath);
    return info.completeBaseName(); // Имя без расширения
}
