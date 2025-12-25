#include "ui/MainWindow.hpp"
#include <QApplication>
#include <QStyleFactory>
#include <QFile>
#include <QTextStream>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // Настройка стиля
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Загрузка стилей
    QFile styleFile(":/styles/default.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&styleFile);
        app.setStyleSheet(stream.readAll());
        styleFile.close();
    }
    
    // Настройка шрифтов
    QFont defaultFont("Arial", 10);
    app.setFont(defaultFont);
    
    // Создание главного окна
    MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}