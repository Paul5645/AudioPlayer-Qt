#include "MainWindow.h"
#include "PlayerController.h"
#include "PlaylistManager.h"
#include "Constants.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QShortcut>
#include <QKeySequence>
#include <QFont>
#include <QIcon>
#include <QApplication>
#include <QFile>

MainWindow::MainWindow(PlayerController *controller, QWidget *parent)
    : QMainWindow(parent)
    , m_controller(controller)
{
    setupUI();
    applyStyles();
    connectSignals();
    setupShortcuts();

    setWindowTitle(AppConstants::APPLICATION_NAME);
    setWindowIcon(QIcon(AppConstants::APP_ICON_PATH));
    resize(AppConstants::DEFAULT_WIDTH, AppConstants::DEFAULT_HEIGHT);
    setMinimumSize(AppConstants::MIN_WIDTH, AppConstants::MIN_HEIGHT);
}

// Инициализация интерфейса
void MainWindow::setupUI()
{
    auto *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(18, 18, 18, 18);
    mainLayout->setSpacing(14);

    // Кнопка выбора папки
    m_openFolderBtn = new QPushButton(this);
    m_openFolderBtn->setIcon(QIcon(AppConstants::UI::ICON_OPEN));
    m_openFolderBtn->setIconSize(QSize(22, 22));
    m_openFolderBtn->setText(AppConstants::UI::OPEN_FOLDER_BTN);
    m_openFolderBtn->setFixedHeight(38);
    m_openFolderBtn->setCursor(Qt::PointingHandCursor);
    mainLayout->addWidget(m_openFolderBtn);

    // Список песен
    m_playlistView = new QListWidget(this);
    m_playlistView->setAlternatingRowColors(true);
    mainLayout->addWidget(m_playlistView, 1);

    // Название текущего трека
    m_trackNameLabel = new QLabel(AppConstants::UI::TRACK_NOT_SELECTED, this);
    m_trackNameLabel->setAlignment(Qt::AlignCenter);
    m_trackNameLabel->setWordWrap(true);
    QFont trackFont = m_trackNameLabel->font();
    trackFont.setPointSize(12);
    trackFont.setBold(true);
    m_trackNameLabel->setFont(trackFont);
    m_trackNameLabel->setContentsMargins(0, 5, 0, 10);
    mainLayout->addWidget(m_trackNameLabel);

    // Слайдер перемотки и таймер
    auto *seekLayout = new QHBoxLayout();
    m_seekSlider = new QSlider(Qt::Horizontal, this);
    m_seekSlider->setRange(0, 0);
    m_timeLabel = new QLabel(AppConstants::UI::TIME_DISPLAY_INITIAL, this);
    m_timeLabel->setFixedWidth(100);
    m_timeLabel->setAlignment(Qt::AlignCenter);
    QFont timeFont = m_timeLabel->font();
    timeFont.setPointSize(9);
    m_timeLabel->setFont(timeFont);
    seekLayout->addWidget(m_seekSlider);
    seekLayout->addWidget(m_timeLabel);
    mainLayout->addLayout(seekLayout);

    // Кнопки управления плеером
    auto *playbackLayout = new QHBoxLayout();
    playbackLayout->setSpacing(12);

    m_prevBtn = new QPushButton(this);
    m_prevBtn->setIcon(QIcon(AppConstants::UI::ICON_PREV));
    m_playPauseBtn = new QPushButton(this);
    m_playPauseBtn->setIcon(QIcon(AppConstants::UI::ICON_PLAY));
    m_stopBtn = new QPushButton(this);
    m_stopBtn->setIcon(QIcon(AppConstants::UI::ICON_STOP));
    m_nextBtn = new QPushButton(this);
    m_nextBtn->setIcon(QIcon(AppConstants::UI::ICON_NEXT));

    for (auto *btn : {m_prevBtn, m_playPauseBtn, m_stopBtn, m_nextBtn}) {
        btn->setFixedSize(52, 52);
        btn->setIconSize(QSize(26, 26));
        btn->setCursor(Qt::PointingHandCursor);
    }

    // Делаем кнопку Play/Pause немного крупнее
    m_playPauseBtn->setFixedSize(64, 64);
    m_playPauseBtn->setIconSize(QSize(32, 32));

    playbackLayout->addStretch();
    playbackLayout->addWidget(m_prevBtn);
    playbackLayout->addWidget(m_playPauseBtn);
    playbackLayout->addWidget(m_stopBtn);
    playbackLayout->addWidget(m_nextBtn);
    playbackLayout->addStretch();
    mainLayout->addLayout(playbackLayout);

    // Регулятор громкости и режимы повтора
    auto *secondaryLayout = new QHBoxLayout();
    secondaryLayout->setSpacing(16);

    // Блок громкости
    m_volumeIcon = new QLabel(this);
    m_volumeIcon->setPixmap(QIcon(AppConstants::UI::ICON_VOLUME).pixmap(24, 24));
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(AppConstants::DEFAULT_VOLUME);
    m_volumeSlider->setFixedWidth(120);

    // Режимы воспроизведения
    m_repeatBtn = new QPushButton(this);
    m_repeatBtn->setIcon(QIcon(AppConstants::UI::ICON_REPEAT));
    m_repeatBtn->setText(AppConstants::UI::REPEAT_OFF_TEXT);
    m_repeatBtn->setFixedHeight(36);
    m_repeatBtn->setCheckable(true);
    m_repeatBtn->setCursor(Qt::PointingHandCursor);

    m_shuffleBtn = new QPushButton(this);
    m_shuffleBtn->setIcon(QIcon(AppConstants::UI::ICON_SHUFFLE));
    m_shuffleBtn->setText(AppConstants::UI::SHUFFLE_OFF_TEXT);
    m_shuffleBtn->setFixedHeight(36);
    m_shuffleBtn->setCheckable(true);
    m_shuffleBtn->setCursor(Qt::PointingHandCursor);

    secondaryLayout->addStretch();
    secondaryLayout->addWidget(m_volumeIcon);
    secondaryLayout->addWidget(m_volumeSlider);
    secondaryLayout->addSpacing(25);
    secondaryLayout->addWidget(m_repeatBtn);
    secondaryLayout->addWidget(m_shuffleBtn);
    secondaryLayout->addStretch();

    mainLayout->addLayout(secondaryLayout);
    mainLayout->addSpacing(5);
}

// Подключение сигналов и слотов
void MainWindow::connectSignals()
{
    // События кнопок управления
    connect(m_openFolderBtn, &QPushButton::clicked, this, &MainWindow::onOpenFolder);
    connect(m_playPauseBtn, &QPushButton::clicked, m_controller, &PlayerController::playPause);
    connect(m_stopBtn, &QPushButton::clicked, m_controller, &PlayerController::stop);
    connect(m_nextBtn, &QPushButton::clicked, m_controller, &PlayerController::nextTrack);
    connect(m_prevBtn, &QPushButton::clicked, m_controller, &PlayerController::previousTrack);

    // События слайдера перемотки трека
    connect(m_seekSlider, &QSlider::sliderPressed, this, [this]() {
        m_seekSliderPressed = true;
    });
    connect(m_seekSlider, &QSlider::sliderReleased, this, [this]() {
        m_seekSliderPressed = false;
        onSeekSliderMoved(m_seekSlider->value());
    });
    connect(m_seekSlider, &QSlider::sliderMoved, this, &MainWindow::onSeekSliderMoved);

    // Изменение громкости
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::onVolumeSliderChanged);

    // Выбор трека двойным кликом
    connect(m_playlistView, &QListWidget::itemDoubleClicked, this, &MainWindow::onTrackDoubleClicked);

    // Кнопки режимов повтора и случайного воспроизведения
    connect(m_repeatBtn, &QPushButton::clicked, this, &MainWindow::onRepeatClicked);
    connect(m_shuffleBtn, &QPushButton::clicked, this, &MainWindow::onShuffleClicked);

    // Обработка сигналов от контроллера
    connect(m_controller, &PlayerController::playlistUpdated, this, &MainWindow::onPlaylistUpdated);
    connect(m_controller, &PlayerController::trackInfoUpdated, this, &MainWindow::onTrackInfoUpdated);
    connect(m_controller, &PlayerController::positionUpdated, this, &MainWindow::onPositionUpdated);
    connect(m_controller, &PlayerController::playbackStateUpdated, this, &MainWindow::onPlaybackStateUpdated);
    connect(m_controller, &PlayerController::currentIndexChanged, this, &MainWindow::onCurrentIndexChanged);
    connect(m_controller, &PlayerController::errorMessage, this, &MainWindow::onError);

    // Устанавливаем громкость по умолчанию
    onVolumeSliderChanged(m_volumeSlider->value());
}

// Настройка горячих клавиш
void MainWindow::setupShortcuts()
{
    // Пробел — Старт / Пауза
    auto *spaceShortcut = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(spaceShortcut, &QShortcut::activated, m_controller, &PlayerController::playPause);

    // Ctrl+O — Открыть папку
    auto *openShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+O")), this);
    connect(openShortcut, &QShortcut::activated, this, &MainWindow::onOpenFolder);
}

// Загрузка стилей QSS
void MainWindow::applyStyles()
{
    QFile file(AppConstants::STYLESHEET_PATH);
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        qApp->setStyleSheet(styleSheet);
        file.close();
    }

    // Имена объектов для стилизации через QSS
    m_openFolderBtn->setObjectName(QStringLiteral("openFolderBtn"));
    m_trackNameLabel->setObjectName(QStringLiteral("trackNameLabel"));
    m_timeLabel->setObjectName(QStringLiteral("timeLabel"));
}

// Обработчики событий (слоты)

void MainWindow::onOpenFolder()
{
    QString dir = QFileDialog::getExistingDirectory(
        this,
        AppConstants::UI::SELECT_FOLDER_TITLE,
        QString(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );

    if (!dir.isEmpty()) {
        m_controller->openFolder(dir);
    }
}

void MainWindow::onPlaylistUpdated(const QStringList &trackNames)
{
    m_playlistView->clear();
    for (int i = 0; i < trackNames.size(); ++i) {
        auto *item = new QListWidgetItem(
            AppConstants::UI::PLAYLIST_ITEM_FORMAT.arg(i + 1, 2, 10, QChar(' ')).arg(trackNames.at(i))
        );
        m_playlistView->addItem(item);
    }
}

void MainWindow::onTrackInfoUpdated(const QString &trackName)
{
    m_trackNameLabel->setText(trackName);
}

void MainWindow::onPositionUpdated(qint64 position, qint64 duration)
{
    // Меняем положение ползунка, только если пользователь сам его не двигает
    if (!m_seekSliderPressed) {
        m_seekSlider->setMaximum(static_cast<int>(duration));
        m_seekSlider->setValue(static_cast<int>(position));
    }

    // Текст текущего времени трека
    m_timeLabel->setText(
        QStringLiteral("%1 / %2").arg(formatTime(position), formatTime(duration))
    );
}

void MainWindow::onPlaybackStateUpdated(bool isPlaying)
{
    m_playPauseBtn->setIcon(QIcon(isPlaying ? AppConstants::UI::ICON_PAUSE : AppConstants::UI::ICON_PLAY));
}

void MainWindow::onCurrentIndexChanged(int index)
{
    // Подсвечиваем активный трек жирным шрифтом
    for (int i = 0; i < m_playlistView->count(); ++i) {
        QListWidgetItem *item = m_playlistView->item(i);
        QFont font = item->font();
        font.setBold(i == index);
        item->setFont(font);
    }
    m_playlistView->setCurrentRow(index);
    m_playlistView->scrollToItem(m_playlistView->currentItem());
}

void MainWindow::onRepeatClicked()
{
    // Переключение по кругу: Обычный -> Повтор трека -> Повтор всех
    m_currentRepeatState = (m_currentRepeatState + 1) % 3;

    PlaylistManager::PlayMode mode;
    QString label;

    switch (m_currentRepeatState) {
    case 0:
        mode = PlaylistManager::Sequential;
        label = AppConstants::UI::REPEAT_OFF_TEXT;
        m_repeatBtn->setChecked(false);
        break;
    case 1:
        mode = PlaylistManager::RepeatOne;
        label = AppConstants::UI::REPEAT_ONE_TEXT;
        m_repeatBtn->setChecked(true);
        break;
    case 2:
        mode = PlaylistManager::RepeatAll;
        label = AppConstants::UI::REPEAT_ALL_TEXT;
        m_repeatBtn->setChecked(true);
        break;
    default:
        mode = PlaylistManager::Sequential;
        label = AppConstants::UI::REPEAT_OFF_TEXT;
        m_repeatBtn->setChecked(false);
        break;
    }

    m_repeatBtn->setText(label);

    // Если был активен случайный порядок, отключаем его
    if (m_shuffleActive && m_currentRepeatState != 0) {
        m_shuffleActive = false;
        m_shuffleBtn->setChecked(false);
        m_shuffleBtn->setText(QStringLiteral("  ") + AppConstants::UI::SHUFFLE_OFF_TEXT);
    }

    m_controller->setPlayMode(mode);
}

void MainWindow::onShuffleClicked()
{
    m_shuffleActive = !m_shuffleActive;

    if (m_shuffleActive) {
        m_shuffleBtn->setText(AppConstants::UI::SHUFFLE_ON_TEXT);
        m_shuffleBtn->setChecked(true);

        // Отключаем режим повтора
        m_currentRepeatState = 0;
        m_repeatBtn->setText(AppConstants::UI::REPEAT_OFF_TEXT);
        m_repeatBtn->setChecked(false);

        m_controller->setPlayMode(PlaylistManager::Shuffle);
    } else {
        m_shuffleBtn->setText(AppConstants::UI::SHUFFLE_OFF_TEXT);
        m_shuffleBtn->setChecked(false);

        m_controller->setPlayMode(PlaylistManager::Sequential);
    }
}

void MainWindow::onSeekSliderMoved(int value)
{
    m_controller->seekTo(static_cast<qint64>(value));
}

void MainWindow::onVolumeSliderChanged(int value)
{
    float volume = static_cast<float>(value) / 100.0f;
    m_controller->setVolume(volume);

    // Меняем иконку звука при нулевой громкости
    if (value == 0) {
        m_volumeIcon->setPixmap(QIcon(AppConstants::UI::ICON_MUTE).pixmap(24, 24));
    } else {
        m_volumeIcon->setPixmap(QIcon(AppConstants::UI::ICON_VOLUME).pixmap(24, 24));
    }
}

void MainWindow::onTrackDoubleClicked(QListWidgetItem *item)
{
    int index = m_playlistView->row(item);
    m_controller->selectTrack(index);
}

void MainWindow::onError(const QString &message)
{
    QMessageBox::warning(this, AppConstants::UI::ERROR_TITLE, message);
}

// Вспомогательные методы

QString MainWindow::formatTime(qint64 ms)
{
    int totalSeconds = static_cast<int>(ms / 1000);
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    return QStringLiteral("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));
}
