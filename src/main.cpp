#include <QApplication>
#include <QSurfaceFormat> 
#include <cstdlib> // Для qputenv

#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    // --- НАСТРОЙКА ГРАФИЧЕСКОГО ДРАЙВЕРА ---
    
    // 1. Принудительно заставляем Qt использовать OpenGL.
    // На Windows по умолчанию включается DirectX, который НЕ ПОНИМАЕТ наши шейдеры.
    qputenv("QT3D_RENDERER", "opengl");
    qputenv("QSG_RHI_BACKEND", "opengl");

    // 2. Настраиваем параметры OpenGL (Версия 3.3 Core - самая стабильная)
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setVersion(3, 3);
    format.setDepthBufferSize(24); // Включаем буфер глубины
    format.setSamples(4);          // Включаем сглаживание (MSAA 4x)
    QSurfaceFormat::setDefaultFormat(format);

    // 3. Настройка для High-DPI мониторов (2K/4K)
    // Это важно для вашего 32-дюймового экрана
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}