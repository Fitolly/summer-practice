#include "product_manager_window.h"
#include <QHeaderView>
#include <QStringList>
#include <stdexcept>
#include <iostream>

ProductManagerWindow::ProductManagerWindow(QWidget* parent) : QWidget(parent) {
    // Настраиваем элементы GUI
    setup_user_interface();

    // Связываем сигналы кнопок со слотами обработки
    connect(button_add_product, &QPushButton::clicked, this, &ProductManagerWindow::handle_add_product_click);
    connect(button_clear_table, &QPushButton::clicked, this, &ProductManagerWindow::handle_clear_table_click);
}

void ProductManagerWindow::setup_user_interface() {
    this->setWindowTitle("Product Inventory Manager");
    this->resize(600, 400);

    // Инициализация полей ввода и подсказок
    line_edit_name = new QLineEdit(this);
    line_edit_name->setPlaceholderText("Product Name");

    line_edit_quantity = new QLineEdit(this);
    line_edit_quantity->setPlaceholderText("Quantity (Integer)");

    line_edit_price = new QLineEdit(this);
    line_edit_price->setPlaceholderText("Price (Decimal)");

    button_add_product = new QPushButton("Add Product", this);
    button_clear_table = new QPushButton("Clear All", this);

    // Настройка таблицы согласно Варианту 3 (название, количество, цена)
    table_widget_products = new QTableWidget(this);
    table_widget_products->setColumnCount(3);
    QStringList headers;
    headers << "Product Name (QString)" << "Quantity (int16_t)" << "Price (double)";
    table_widget_products->setHorizontalHeaderLabels(headers);
    table_widget_products->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Компоновка полей ввода в одну горизонтальную линию
    QHBoxLayout* input_layout = new QHBoxLayout();
    input_layout->addWidget(line_edit_name);
    input_layout->addWidget(line_edit_quantity);
    input_layout->addWidget(line_edit_price);

    // Компоновка кнопок управления
    QHBoxLayout* button_layout = new QHBoxLayout();
    button_layout->addWidget(button_add_product);
    button_layout->addWidget(button_clear_table);

    // Главная вертикальная компоновка окна
    QVBoxLayout* main_layout = new QVBoxLayout(this);
    main_layout->addLayout(input_layout);
    main_layout->addLayout(button_layout);
    main_layout->addWidget(table_widget_products);

    this->setLayout(main_layout);
}

void ProductManagerWindow::handle_add_product_click() {
    try {
        QString product_name = line_edit_name->text();
        QString quantity_text = line_edit_quantity->text();
        QString price_text = line_edit_price->text();

        // Проверка на пустые поля ввода
        if (product_name.isEmpty() || quantity_text.isEmpty() || price_text.isEmpty()) {
            throw std::runtime_error("Error: All input fields must be filled.");
        }

        // Валидация и перевод количества в тип int16_t (qint16)
        bool quantity_conversion_ok = false;
        int32_t temporary_quantity = quantity_text.toInt(&quantity_conversion_ok);
        if (!quantity_conversion_ok || temporary_quantity < 0 || temporary_quantity > 32767) {
            throw std::logic_error("Error: Invalid quantity value or out of range for int16_t.");
        }
        int16_t product_quantity = static_cast<int16_t>(temporary_quantity);

        // Валидация и перевод цены в тип double (qreal)
        bool price_conversion_ok = false;
        double product_price = price_text.toDouble(&price_conversion_ok);
        if (!price_conversion_ok || product_price < 0.0) {
            throw std::logic_error("Error: Invalid decimal price value specified.");
        }

        // Добавление новой строки в таблицу
        int32_t current_row_index = table_widget_products->rowCount();
        table_widget_products->insertRow(current_row_index);

        // Создание элементов таблицы для каждого поля
        QTableWidgetItem* name_item = new QTableWidgetItem(product_name);
        QTableWidgetItem* quantity_item = new QTableWidgetItem(QString::number(product_quantity));
        QTableWidgetItem* price_item = new QTableWidgetItem(QString::number(product_price, 'f', 2));

        table_widget_products->setItem(current_row_index, 0, name_item);
        table_widget_products->setItem(current_row_index, 1, quantity_item);
        table_widget_products->setItem(current_row_index, 2, price_item);

        // Очистка полей ввода после успешного добавления
        line_edit_name->clear();
        line_edit_quantity->clear();
        line_edit_price->clear();
    }
    catch (const std::logic_error& error) {
        // Ошибка некорректных форматов числовых данных
        std::cerr << "Caught logic error exception: " << error.what() << std::endl;
    }
    catch (const std::runtime_error& error) {
        // Ошибка пустых полей ввода
        std::cerr << "Caught runtime error exception: " << error.what() << std::endl;
    }
    catch (const std::exception& error) {
        std::cerr << "Caught general standard exception: " << error.what() << std::endl;
    }
}

void ProductManagerWindow::handle_clear_table_click() {
    // Полная очистка строк таблицы результатов
    table_widget_products->setRowCount(0);
}