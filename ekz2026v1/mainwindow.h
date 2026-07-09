#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLineEdit>
#include <QKeyEvent>
#include <QContextMenuEvent>
#include "comp_template.h"
#include "comp.h"
#include "bag.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    // Перегрузка системных событий (клавиатура и правая кнопка мыши)
    void keyPressEvent(QKeyEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

private slots:
    void on_loadComp1Button_clicked();
    void on_loadComp2Button_clicked();
    void on_loadBag1Button_clicked();
    void on_loadBag2Button_clicked();
    void on_mergeCompButton_clicked();
    void on_mergeBagButton_clicked();

    // Слот для кнопки выполнения сортировок
    void on_executeSortButton_clicked();
    void on_searchByNameButton_clicked();

    // Слоты для программного добавления/удаления из виджетов
    void on_addItemButton_clicked();
    void on_deleteItemButton_clicked();

private:
    Ui::MainWindow* ui;

    COMP<Comp> comp1;
    COMP<Comp> comp2;
    COMP<Comp> comp3;

    COMP<Bag> bag1;
    COMP<Bag> bag2;
    COMP<Bag> bag3;

    void refreshVisualDisplays();
};

#endif