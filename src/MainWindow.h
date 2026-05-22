#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QSlider>
#include <QLabel>
#include <QPushButton>

class PlayerController;

// Главное окно приложения (интерфейс плеера)
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(PlayerController *controller, QWidget *parent = nullptr);

private slots:
    // Обработчики сигналов от UI и контроллера
    void onOpenFolder();
    void onPlaylistUpdated(const QStringList &trackNames);
    void onTrackInfoUpdated(const QString &trackName);
    void onPositionUpdated(qint64 position, qint64 duration);
    void onPlaybackStateUpdated(bool isPlaying);
    void onCurrentIndexChanged(int index);
    void onRepeatClicked();
    void onShuffleClicked();
    void onSeekSliderMoved(int value);
    void onVolumeSliderChanged(int value);
    void onTrackDoubleClicked(QListWidgetItem *item);
    void onError(const QString &message);

private:
    // Инициализация интерфейса
    void setupUI();
    void connectSignals();
    void setupShortcuts();
    void applyStyles();

    // Перевод миллисекунд в строку формата mm:ss
    static QString formatTime(qint64 ms);

    PlayerController *m_controller; // Указатель на контроллер логики

    // Элементы интерфейса (виджеты)
    QPushButton *m_openFolderBtn;
    QListWidget *m_playlistView;
    QLabel      *m_trackNameLabel;
    QSlider     *m_seekSlider;
    QLabel      *m_timeLabel;
    QPushButton *m_prevBtn;
    QPushButton *m_playPauseBtn;
    QPushButton *m_stopBtn;
    QPushButton *m_nextBtn;
    QSlider     *m_volumeSlider;
    QLabel      *m_volumeIcon;
    QPushButton *m_repeatBtn;
    QPushButton *m_shuffleBtn;

    // Внутреннее состояние UI
    int m_currentRepeatState = 0; // 0 - выкл, 1 - повтор трека, 2 - повтор плейлиста
    bool m_shuffleActive = false; // Флаг случайного воспроизведения
    bool m_seekSliderPressed = false; // Флаг перетаскивания ползунка перемотки
};

#endif // MAINWINDOW_H
