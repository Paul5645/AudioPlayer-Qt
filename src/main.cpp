#include <QApplication>
#include "AudioService.h"
#include "PlaylistManager.h"
#include "PlayerController.h"
#include "MainWindow.h"
#include "Constants.h"

// Главная точка входа
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(AppConstants::APPLICATION_NAME);
    app.setApplicationVersion(AppConstants::APPLICATION_VERSION);

    // Создаем основные службы воспроизведения
    AudioService audioService;
    PlaylistManager playlistManager;

    // Контроллер связывает службы и UI
    PlayerController controller(&audioService, &playlistManager);

    // Инициализация и показ главного окна
    MainWindow window(&controller);
    window.show();

    // Запуск цикла обработки событий Qt
    return app.exec();
}
