#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>
#include <QSlider>
#include <QTableWidget>
#include <QListWidget>
#include <QKeyEvent>
#include "game_widget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    GameWidget* game_view;

    QLabel* speed_label;
    QLabel* time_label;
    QLabel* score_label;

    QComboBox* car_select;
    QComboBox* trajectory_select;
    QLineEdit* lanes_input;
    QLineEdit* length_input;
    QSlider* speed_slider;

    QTableWidget* history_table;
    QListWidget* log_list;

    void setup_ui();
    void sync_game_params();

protected:
    void keyPressEvent(QKeyEvent* event) override;

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void handle_start();
    void handle_stop();
    void handle_save();
    void handle_load();
    void update_dashboard();
};

#endif