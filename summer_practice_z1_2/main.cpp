#include <QApplication>
#include "product_manager_window.h"

int main(int argc, char *argv[]) {
    // Инициализация графического движка Qt Widgets
    QApplication app(argc, argv);

    // Инстанцирование и отображение нашего кастомного GUI окна товаров
    ProductManagerWindow window;
    window.show();

    // Запуск главного бесконечного цикла обработки сигналов
    return app.exec();
}