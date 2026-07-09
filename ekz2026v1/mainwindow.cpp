#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QMenu>
#include <QIcon>
#include <QPixmap>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // Первоначальная настройка QTableWidget (3 колонки для электроники/сумок)
    ui->tableWidget->setColumnCount(3);
    QStringList headers;
    headers << "Icon / Name" << "Section" << "Price / Quantity";
    ui->tableWidget->setHorizontalHeaderLabels(headers);
}

MainWindow::~MainWindow() {
    delete ui;
}

// Пункт 3: Обработка нажатий клавиш клавиатуры
void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Delete) {
        // Если нажат Delete — удаляем выбранный элемент
        on_deleteItemButton_clicked();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

// Пункт 5: Обработка нажатия правой кнопки мыши (всплывающее контекстное меню)
void MainWindow::contextMenuEvent(QContextMenuEvent* event) {
    QMenu menu(this);
    QAction* clearAction = menu.addAction("Clear All Fields and Lists");
    connect(clearAction, &QAction::triggered, this, [this]() {
        comp1.clear(); comp2.clear(); comp3.clear();
        bag1.clear(); bag2.clear(); bag3.clear();
        refreshVisualDisplays();
    });
    menu.exec(event->globalPos());
}

// Функция отображения данных в QListWidget и QTableWidget (Пункты 4, 7)
void MainWindow::refreshVisualDisplays() {
    ui->listWidget->clear();
    ui->tableWidget->setRowCount(0);

    // Загружаем иконку-картинку (Пункт 4)
    QIcon itemIcon;
    QPixmap pix("icon.png"); // Файл icon.png должен лежать в папке сборки/проекта
    if (!pix.isNull()) {
        itemIcon = QIcon(pix);
    }

    int32_t row = 0;
    // Выводим элементы из объединенного контейнера электроники comp3
    for (int32_t i = 0; i < comp3.get_count(); ++i) {
        QString textRepresentation = QString("%1 [%2] — $%3")
                                         .arg(comp3[i].name).arg(comp3[i].section).arg(comp3[i].price);

        // Добавление в QListWidget (Пункт 7)
        QListWidgetItem* listRow = new QListWidgetItem(itemIcon, textRepresentation);
        ui->listWidget->addItem(listRow);

        // Добавление в QTableWidget (Пункт 7)
        ui->tableWidget->insertRow(row);
        QTableWidgetItem* nameItem = new QTableWidgetItem(itemIcon, comp3[i].name);
        QTableWidgetItem* secItem = new QTableWidgetItem(comp3[i].section);
        QTableWidgetItem* priceItem = new QTableWidgetItem(QString::number(comp3[i].price));

        ui->tableWidget->setItem(row, 0, nameItem);
        ui->tableWidget->setItem(row, 1, secItem);
        ui->tableWidget->setItem(row, 2, priceItem);
        row++;
    }
}

// Пункт 1: Считать ограничение размера из текстового поля (если заполнено)
void MainWindow::on_loadComp1Button_clicked() {
    QString filename = QFileDialog::getOpenFileName(this, "Open Comp Data 1", "", "Text Files (*.txt)");
    if (filename.isEmpty()) return;

    std::ifstream fin(filename.toStdString());
    if (!fin.is_open()) return;

    comp1.clear();

    // Читаем лимит из поля размера (Пункт 1)
    bool ok = false;
    int32_t limitSize = ui->sizeLimitEdit->text().toInt(&ok);
    if (!ok || limitSize <= 0) limitSize = 9999; // Если не задано, читаем всё

    Comp item;
    int32_t loaded = 0;
    while (fin >> item && loaded < limitSize) {
        comp1.add(item);
        loaded++;
    }
    fin.close();
    QMessageBox::information(this, "Done", "Loaded comp1 package.");
}

void MainWindow::on_loadComp2Button_clicked() {
    QString filename = QFileDialog::getOpenFileName(this, "Open Comp Data 2", "", "Text Files (*.txt)");
    if (filename.isEmpty()) return;
    std::ifstream fin(filename.toStdString());
    if (!fin.is_open()) return;
    comp2.clear();
    Comp item;
    while (fin >> item) comp2.add(item);
    fin.close();
}

void MainWindow::on_loadBag1Button_clicked() {
    QString filename = QFileDialog::getOpenFileName(this, "Open Bag Data 1", "", "Text Files (*.txt)");
    if (filename.isEmpty()) return;
    std::ifstream fin(filename.toStdString());
    if (!fin.is_open()) return;
    bag1.clear();
    Bag item;
    while (fin >> item) bag1.add(item);
    fin.close();
}

void MainWindow::on_loadBag2Button_clicked() {
    QString filename = QFileDialog::getOpenFileName(this, "Open Bag Data 2", "", "Text Files (*.txt)");
    if (filename.isEmpty()) return;
    std::ifstream fin(filename.toStdString());
    if (!fin.is_open()) return;
    bag2.clear();
    Bag item;
    while (fin >> item) bag2.add(item);
    fin.close();
}

void MainWindow::on_mergeCompButton_clicked() {
    comp3 = comp1 + comp2;
    refreshVisualDisplays();
}

void MainWindow::on_mergeBagButton_clicked() {
    bag3 = bag1 + bag2;
    // Для наглядности выведем мешок в таблицу
    ui->tableWidget->setRowCount(0);
    for (int32_t i = 0; i < bag3.get_count(); ++i) {
        ui->tableWidget->insertRow(i);
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(bag3[i].name));
        ui->tableWidget->setItem(i, 1, new QTableWidgetItem(bag3[i].section));
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(bag3[i].quantity)));
    }
}

// Пункты 6 и 11: Выбор типа сортировки через QComboBox и направление
void MainWindow::on_executeSortButton_clicked() {
    int32_t algorithmIndex = ui->sortTypeComboBox->currentIndex(); // 0: Bubble, 1: Selection, 2: std::sort
    bool ascending = ui->ascendingRadioButton->isChecked();

    if (algorithmIndex == 0) {
        comp3.sort_bubble(ascending);
    } else if (algorithmIndex == 1) {
        comp3.sort_selection(ascending);
    } else {
        comp3.sort_std_sort(ascending);
    }

    refreshVisualDisplays();
}

// Пункты 8 и 9: Ручное добавление элементов через интерфейс
void MainWindow::on_addItemButton_clicked() {
    Comp dummy;
    std::strncpy(dummy.name, ui->nameInputEdit->text().toStdString().c_str(), 29);
    std::strncpy(dummy.section, ui->sectionInputEdit->text().toStdString().c_str(), 14);
    dummy.price = ui->priceInputEdit->text().toDouble();

    comp3.add(dummy);
    refreshVisualDisplays();
}

// Пункты 8 и 9: Удаление выбранных элементов из QTableWidget и QListWidget
void MainWindow::on_deleteItemButton_clicked() {
    int32_t currentListRow = ui->listWidget->currentRow();
    int32_t currentTableId = ui->tableWidget->currentRow();

    // Удаляем из контейнера по выбранному индексу
    if (currentListRow >= 0) {
        comp3.remove(currentListRow);
    } else if (currentTableId >= 0) {
        comp3.remove(currentTableId);
    }

    refreshVisualDisplays();
}

void MainWindow::on_searchByNameButton_clicked() {
    std::string searchName = ui->searchNameEdit->text().toStdString();
    ui->listWidget->clear();

    for (int32_t i = 0; i < comp3.get_count(); ++i) {
        if (std::strcmp(comp3[i].name, searchName.c_str()) == 0) {
            ui->listWidget->addItem(QString("Found: %1 in section %2").arg(comp3[i].name).arg(comp3[i].section));
        }
    }
}