#include "game_widget.h"
#include <stdexcept>
#include <cstdlib>

// Вспомогательная функция очистки фона. Теперь она вызывается ОДИН раз для каждого файла
QPixmap pre_remove_background(const QString& path) {
    QPixmap pix(path);
    if (pix.isNull()) return pix;

    QImage img = pix.toImage().convertToFormat(QImage::Format_ARGB32);
    if (img.width() > 0 && img.height() > 0) {
        QRgb bg_color = img.pixel(0, 0);

        for (int y = 0; y < img.height(); ++y) {
            for (int x = 0; x < img.width(); ++x) {
                QRgb current = img.pixel(x, y);
                if (current == bg_color ||
                    (qRed(current) > 225 && qGreen(current) > 225 && qBlue(current) > 225) ||
                    (qAbs(qRed(current) - qGreen(current)) < 8 && qAbs(qGreen(current) - qBlue(current)) < 8 && qRed(current) > 190)) {
                    img.setPixel(x, y, qRgba(0, 0, 0, 0));
                }
            }
        }
    }
    return QPixmap::fromImage(img);
}

GameWidget::GameWidget(QWidget* parent)
    : QWidget(parent), lanes_count(3), road_length(1000), trajectory_type(0),
    score(0), elapsed_time(0), is_game_over(false) {

    setMinimumSize(400, 500);
    update_timer = new QTimer(this);
    obstacle_timer = new QTimer(this);

    // КЭШИРОВАНИЕ ГРАФИКИ: загружаем и очищаем всё один раз при запуске
    fence_cache = pre_remove_background("fence.png");
    cone_cache = pre_remove_background("cone.png");
    puddle_cache = pre_remove_background("puddle.png");
    obs_car_cache = pre_remove_background("obstacle_car.png");

    connect(update_timer, &QTimer::timeout, this, [this]() {
        if (is_game_over) return;

        elapsed_time += 1;
        score += player_car.get_speed() / 20;

        for (int32_t i = 0; i < obstacles.size(); ++i) {
            obstacles[i].y_position += player_car.get_speed() / 8;
        }

        for (auto it = obstacles.begin(); it != obstacles.end();) {
            if (it->y_position > height()) {
                it = obstacles.erase(it);
            } else {
                ++it;
            }
        }

        check_collisions();
        emit stats_changed();
        update();
    });

    connect(obstacle_timer, &QTimer::timeout, this, &GameWidget::spawn_obstacle);
}

GameWidget::~GameWidget() {}

void GameWidget::spawn_obstacle() {
    if (is_game_over) return;
    Obstacle obs;
    obs.lane = std::rand() % lanes_count;
    obs.y_position = -100;
    obs.type = std::rand() % 4;
    obs.is_fence = (obs.type == 0);
    obstacles.append(obs);
}

void GameWidget::check_collisions() {
    int32_t player_y_start = height() - 110;
    int32_t player_y_end = height() - 50;

    for (const auto& obs : obstacles) {
        if (obs.lane == player_car.get_lane()) {
            // Оптимизировали хитбокс под новые фиксированные размеры преград
            if (obs.y_position + 45 >= player_y_start && obs.y_position <= player_y_end) {
                is_game_over = true;
                stop_race();
                emit game_has_ended();
                break;
            }
        }
    }
}

void GameWidget::start_race() {
    if (is_game_over) {
        reset_game();
    }
    update_timer->start(30);

    // БАЛАНС: Сделали появление преград чуть реже (1100 мс), чтобы трасса была проходимой
    obstacle_timer->start(1100);
}

void GameWidget::stop_race() {
    update_timer->stop();
    obstacle_timer->stop();
}

void GameWidget::reset_game() {
    obstacles.clear();
    score = 0;
    elapsed_time = 0;
    is_game_over = false;
    update();
}

void GameWidget::update_parameters(const QString& car_img, int32_t lanes, int32_t length, int32_t trajectory, int32_t speed) {
    if (lanes <= 0 || length <= 0) {
        throw std::invalid_argument("Invalid lane count or road length");
    }
    player_car.set_image_path(car_img);
    // Сразу кэшируем и машинку выбранного игрока при изменении параметров
    player_car_cache = pre_remove_background(car_img);

    player_car.set_speed(speed);
    lanes_count = lanes;
    road_length = length;
    trajectory_type = trajectory;
    update();
}

int32_t GameWidget::get_score() const { return score; }
int32_t GameWidget::get_elapsed_time() const { return elapsed_time / 33; }
int32_t GameWidget::get_current_speed() const { return is_game_over ? 0 : player_car.get_speed(); }
bool GameWidget::get_game_status() const { return is_game_over; }

void GameWidget::move_car_left() {
    if (!is_game_over && player_car.get_lane() > 0) {
        player_car.set_lane(player_car.get_lane() - 1);
        update();
    }
}

void GameWidget::move_car_right() {
    if (!is_game_over && player_car.get_lane() < lanes_count - 1) {
        player_car.set_lane(player_car.get_lane() + 1);
        update();
    }
}

void GameWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    // Трава
    painter.fillRect(rect(), QColor(34, 139, 34));

    int32_t road_width = lanes_count * 60;
    int32_t road_x = (width() - road_width) / 2;

    if (trajectory_type == 1) { road_x += 20; }
    else if (trajectory_type == 2) { road_x -= 20; }

    // Асфальт
    painter.fillRect(road_x, 0, road_width, height(), QColor(45, 45, 45));

    // Разметка
    QPen line_pen(QColor(255, 255, 255), 2, Qt::DashLine);
    painter.setPen(line_pen);
    for (int32_t i = 1; i < lanes_count; ++i) {
        int32_t line_x = road_x + i * 60;
        painter.drawLine(line_x, 0, line_x, height());
    }

    // Отрисовка препятствий из готового КЭША памяти
    for (const auto& obs : obstacles) {
        int32_t obs_x = road_x + obs.lane * 60 + 10;

        if (obs.type == 0) {
            if (!fence_cache.isNull()) {
                painter.drawPixmap(obs_x - 2, obs.y_position, 44, 44, fence_cache);
            } else {
                painter.fillRect(obs_x, obs.y_position + 10, 40, 15, QColor(200, 100, 0));
            }
        }
        else if (obs.type == 1) {
            if (!cone_cache.isNull()) {
                painter.drawPixmap(obs_x + 2, obs.y_position, 36, 36, cone_cache);
            } else {
                painter.setBrush(QColor(255, 69, 0));
                painter.setPen(Qt::NoPen);
                QPolygon cone;
                cone << QPoint(obs_x + 20, obs.y_position)
                     << QPoint(obs_x + 5, obs.y_position + 35)
                     << QPoint(obs_x + 35, obs.y_position + 35);
                painter.drawPolygon(cone);
            }
        }
        else if (obs.type == 2) {
            if (!puddle_cache.isNull()) {
                painter.drawPixmap(obs_x, obs.y_position, 40, 30, puddle_cache);
            } else {
                painter.setBrush(QColor(30, 30, 30, 180));
                painter.drawEllipse(obs_x + 5, obs.y_position + 10, 32, 20);
            }
        }
        else {
            if (!obs_car_cache.isNull()) {
                // Возвращаем встречным машинам крупный, читаемый размер 42x80
                painter.drawPixmap(obs_x - 1, obs.y_position, 42, 80, obs_car_cache);
            } else {
                painter.fillRect(obs_x + 5, obs.y_position, 30, 60, QColor(180, 140, 20));
            }
        }
    }

    // Отрисовка машины игрока из кэша (Фиксированный крупный размер 42x84)
    int32_t car_x = road_x + player_car.get_lane() * 60 + 10;
    if (!player_car_cache.isNull()) {
        painter.drawPixmap(car_x - 1, height() - 130, 42, 84, player_car_cache);
    } else {
        painter.fillRect(car_x + 5, height() - 110, 30, 60, QColor(200, 0, 0));
    }

    // Экран Game Over
    if (is_game_over) {
        painter.fillRect(rect(), QColor(0, 0, 0, 190));
        painter.setPen(QColor(240, 30, 30));
        QFont font = painter.font();
        font.setPointSize(24);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, "GAME OVER\nCrash Detected!");
    }
}