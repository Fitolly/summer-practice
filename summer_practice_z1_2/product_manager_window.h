#ifndef PRODUCT_MANAGER_WINDOW_H
#define PRODUCT_MANAGER_WINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QString>
#include <cstdint>

// Класс главного окна приложения для управления информацией о товарах
class ProductManagerWindow : public QWidget {
    Q_OBJECT // Макрос Qt для поддержки сигналов и слотов

private:
    // Элементы графического интерфейса (Вариант 3)
    QLabel* label_title;
    QLineEdit* line_edit_name;       // Название (QString)
    QLineEdit* line_edit_quantity;   // Количество (qint16 -> int16_t)
    QLineEdit* line_edit_price;      // Цена (qreal -> double)

    QPushButton* button_add_product;
    QPushButton* button_clear_table;
    QTableWidget* table_widget_products;

    // Внутренняя функция для инициализации GUI компонентов
    void setup_user_interface();

private slots:
    // Слоты для обработки нажатий на кнопки
    void handle_add_product_click();
    void handle_clear_table_click();

public:
    ProductManagerWindow(QWidget* parent = nullptr);
    ~ProductManagerWindow() = default;
};

#endif // PRODUCT_MANAGER_WINDOW_H