#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <QString>
#include <QStringList>

namespace AppConstants {
    // Основные настройки
    const QString APPLICATION_NAME = QStringLiteral("AudioPlayer");
    const QString APPLICATION_VERSION = QStringLiteral("1.0");

    // Пути к ресурсам
    const QString APP_ICON_PATH = QStringLiteral(":/icons/app_icon.ico");
    const QString STYLESHEET_PATH = QStringLiteral(":/styles/style.qss");

    // Размеры окна
    const int DEFAULT_WIDTH = 640;
    const int DEFAULT_HEIGHT = 720;
    const int MIN_WIDTH = 480;
    const int MIN_HEIGHT = 650;

    // Логика
    const int REWIND_THRESHOLD_MS = 3000;
    const int DEFAULT_VOLUME = 70;

    // Текстовые константы (UI)
    namespace UI {
        const QString OPEN_FOLDER_BTN = QStringLiteral("Открыть папку");
        const QString TRACK_NOT_SELECTED = QStringLiteral("Трек не выбран");
        const QString TIME_DISPLAY_INITIAL = QStringLiteral("00:00 / 00:00");
        const QString SELECT_FOLDER_TITLE = QStringLiteral("Выберите папку с аудиофайлами");
        const QString ERROR_TITLE = QStringLiteral("Ошибка");
        const QString NO_FILES_ERROR = QStringLiteral("В выбранной папке нет аудиофайлов.");
        
        // Иконки (Пути к ресурсам)
        const QString ICON_PLAY = QStringLiteral(":/icons/play.svg");
        const QString ICON_PAUSE = QStringLiteral(":/icons/pause.svg");
        const QString ICON_STOP = QStringLiteral(":/icons/stop.svg");
        const QString ICON_PREV = QStringLiteral(":/icons/prev.svg");
        const QString ICON_NEXT = QStringLiteral(":/icons/next.svg");
        const QString ICON_VOLUME = QStringLiteral(":/icons/volume.svg");
        const QString ICON_MUTE = QStringLiteral(":/icons/mute.svg");
        const QString ICON_REPEAT = QStringLiteral(":/icons/repeat.svg");
        const QString ICON_SHUFFLE = QStringLiteral(":/icons/shuffle.svg");
        const QString ICON_OPEN = QStringLiteral(":/icons/open.svg");

        // Текстовые подписи (для подсказок или меток)
        const QString REPEAT_OFF_TEXT = QStringLiteral("Повтор: выкл");
        const QString REPEAT_ONE_TEXT = QStringLiteral("Повтор: один");
        const QString REPEAT_ALL_TEXT = QStringLiteral("Повтор: все");
        const QString SHUFFLE_ON_TEXT = QStringLiteral("Случайно: вкл");
        const QString SHUFFLE_OFF_TEXT = QStringLiteral("Случайно: выкл");

        // Форматы строк
        const QString PLAYLIST_ITEM_FORMAT = QStringLiteral("%1.  %2");
        const QString AUDIO_ERROR_FORMAT = QStringLiteral("Ошибка воспроизведения \"%1\": %2");
        const QString FILE_NOT_FOUND_ERROR = QStringLiteral("Файл не найден: %1");
    }

    // Сканирование файлов
    const QStringList SUPPORTED_EXTENSIONS = {
        QStringLiteral("*.mp3"),
        QStringLiteral("*.wav"),
        QStringLiteral("*.ogg")
    };
}

#endif // CONSTANTS_H
