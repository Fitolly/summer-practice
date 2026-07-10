#include "mainwindow.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <fstream>
#include <stdexcept>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setup_ui();
    // Главное окно должно принимать фокус клавиатуры
    setFocusPolicy(Qt::StrongFocus);
}

MainWindow::~MainWindow() {}

void MainWindow::setup_ui() {
    QWidget* central_widget = new QWidget(this);
    setCentralWidget(central_widget);

    QHBoxLayout* main_layout = new QHBoxLayout(central_widget);
    QVBoxLayout* left_panel = new QVBoxLayout();

    QHBoxLayout* dash_layout = new QHBoxLayout();
    speed_label = new QLabel("Speed: 0 km/h", this);
    time_label = new QLabel("Time: 0 s", this);
    score_label = new QLabel("Score: 0", this);
    dash_layout->addWidget(speed_label);
    dash_layout->addWidget(time_label);
    dash_layout->addWidget(score_label);
    left_panel->addLayout(dash_layout);

    game_view = new GameWidget(central_widget);
    left_panel->addWidget(game_view);
    main_layout->addLayout(left_panel, 2);

    QGridLayout* controls_layout = new QGridLayout();

    car_select = new QComboBox(central_widget);
    car_select->addItem("Red Sportscar", "car1.png");
    car_select->addItem("Heavy Truck", "car2.png");
    car_select->addItem("Blue Sedan", "car3.png");
    car_select->addItem("Retro Classic", "car4.png");
    controls_layout->addWidget(new QLabel("Select Vehicle:", central_widget), 0, 0);
    controls_layout->addWidget(car_select, 0, 1);

    trajectory_select = new QComboBox(central_widget);
    trajectory_select->addItem("Straight Road", 0);
    trajectory_select->addItem("Left Curved Road", 1);
    trajectory_select->addItem("Right Curved Road", 2);
    controls_layout->addWidget(new QLabel("Trajectory:", central_widget), 1, 0);
    controls_layout->addWidget(trajectory_select, 1, 1);

    lanes_input = new QLineEdit("3", central_widget);
    controls_layout->addWidget(new QLabel("Lanes Count:", central_widget), 2, 0);
    controls_layout->addWidget(lanes_input, 2, 1);

    length_input = new QLineEdit("1500", central_widget);
    controls_layout->addWidget(new QLabel("Road Length:", central_widget), 3, 0);
    controls_layout->addWidget(length_input, 3, 1);

    speed_slider = new QSlider(Qt::Horizontal, central_widget);
    speed_slider->setRange(30, 240);
    speed_slider->setValue(90);
    controls_layout->addWidget(new QLabel("Target Speed:", central_widget), 4, 0);
    controls_layout->addWidget(speed_slider, 4, 1);

    QPushButton* start_btn = new QPushButton("Start / Restart", central_widget);
    QPushButton* stop_btn = new QPushButton("Stop Race", central_widget);
    QPushButton* save_btn = new QPushButton("Save Config", central_widget);
    QPushButton* load_btn = new QPushButton("Load Config", central_widget);

    controls_layout->addWidget(start_btn, 5, 0);
    controls_layout->addWidget(stop_btn, 5, 1);
    controls_layout->addWidget(save_btn, 6, 0);
    controls_layout->addWidget(load_btn, 6, 1);

    // Отключаем фокус у интерфейсных элементов, чтобы они не забирали на себя стрелочки клавиатуры
    car_select->setFocusPolicy(Qt::NoFocus);
    trajectory_select->setFocusPolicy(Qt::NoFocus);
    lanes_input->setFocusPolicy(Qt::NoFocus);
    length_input->setFocusPolicy(Qt::NoFocus);
    speed_slider->setFocusPolicy(Qt::NoFocus);
    start_btn->setFocusPolicy(Qt::NoFocus);
    stop_btn->setFocusPolicy(Qt::NoFocus);
    save_btn->setFocusPolicy(Qt::NoFocus);
    load_btn->setFocusPolicy(Qt::NoFocus);

    history_table = new QTableWidget(5, 3, central_widget);
    history_table->setHorizontalHeaderLabels(QStringList() << "Lanes" << "Trajectory" << "Max Score");
    history_table->setFocusPolicy(Qt::NoFocus);
    controls_layout->addWidget(history_table, 7, 0, 1, 2);

    log_list = new QListWidget(central_widget);
    log_list->setFocusPolicy(Qt::NoFocus);
    controls_layout->addWidget(log_list, 8, 0, 1, 2);

    main_layout->addLayout(controls_layout, 1);

    connect(start_btn, &QPushButton::clicked, this, &MainWindow::handle_start);
    connect(stop_btn, &QPushButton::clicked, this, &MainWindow::handle_stop);
    connect(save_btn, &QPushButton::clicked, this, &MainWindow::handle_save);
    connect(load_btn, &QPushButton::clicked, this, &MainWindow::handle_load);
    connect(game_view, &GameWidget::stats_changed, this, &MainWindow::update_dashboard);

    connect(game_view, &GameWidget::game_has_ended, this, [this]() {
        log_list->addItem(QString("CRASH! Game over. Final Score: %1").arg(game_view->get_score()));
        QMessageBox::warning(this, "Race Over", "You crashed into an obstacle!");
    });
}

void MainWindow::sync_game_params() {
    try {
        QString car_img = car_select->currentData().toString();
        int32_t traj = trajectory_select->currentData().toInt();
        int32_t lanes = lanes_input->text().toInt();
        int32_t length = length_input->text().toInt();
        int32_t speed = speed_slider->value();

        if(lanes <= 0 || length <= 0) {
            throw std::domain_error("Operational values must be positive numbers");
        }

        game_view->update_parameters(car_img, lanes, length, traj, speed);
    }
    catch (const std::exception& err) {
        QMessageBox::critical(this, "Runtime Error", err.what());
    }
}

void MainWindow::handle_start() {
    sync_game_params();
    game_view->start_race();
    this->setFocus(); // Принудительно отдаем фокус главному окну для перехвата нажатий клавиатуры
    log_list->addItem("New race sequence initiated");
}

void MainWindow::handle_stop() {
    game_view->stop_race();
    log_list->addItem("Race paused");
}

void MainWindow::handle_save() {
    std::ofstream fout("config.txt");
    if (!fout.is_open()) {
        QMessageBox::warning(this, "File Error", "Cannot write configuration data");
        return;
    }
    fout << lanes_input->text().toStdString() << "\n"
         << length_input->text().toStdString() << "\n"
         << speed_slider->value() << "\n";
    fout.close();
    log_list->addItem("Configuration successfully saved to disk");
}

void MainWindow::handle_load() {
    std::ifstream fin("config.txt");
    if (!fin.is_open()) {
        QMessageBox::warning(this, "File Error", "No saved configurations found");
        return;
    }
    std::string lanes, length;
    int32_t speed;
    if (fin >> lanes >> length >> speed) {
        lanes_input->setText(QString::fromStdString(lanes));
        length_input->setText(QString::fromStdString(length));
        speed_slider->setValue(speed);
        log_list->addItem("Configuration profile sync complete");
    }
    fin.close();
}

void MainWindow::update_dashboard() {
    speed_label->setText(QString("Speed: %1 km/h").arg(game_view->get_current_speed()));
    time_label->setText(QString("Time: %1 s").arg(game_view->get_elapsed_time()));
    score_label->setText(QString("Score: %1").arg(game_view->get_score()));
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Left || event->key() == Qt::Key_A) {
        game_view->move_car_left();
    } else if (event->key() == Qt::Key_Right || event->key() == Qt::Key_D) {
        game_view->move_car_right();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}