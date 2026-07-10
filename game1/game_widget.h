#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QWidget>
#include <QTimer>
#include <QPainter>
#include <QPixmap>
#include <QVector>
#include <cstdint>
#include "car.h"

struct Obstacle {
    int32_t lane;
    int32_t y_position;
    int32_t type; // 0 - забор, 1 - конус, 2 - лужа, 3 - чужая машина (теперь тип фиксирован!)
    bool is_fence;
};

class GameWidget : public QWidget {
    Q_OBJECT

private:
    Car player_car;
    QVector<Obstacle> obstacles;

    int32_t lanes_count;
    int32_t road_length;
    int32_t trajectory_type;
    int32_t score;
    int32_t elapsed_time;
    bool is_game_over;

    QTimer* update_timer;
    QTimer* obstacle_timer;

    void spawn_obstacle();
    void check_collisions();

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit GameWidget(QWidget* parent = nullptr);
    ~GameWidget();

    void start_race();
    void stop_race();
    void reset_game();
    void update_parameters(const QString& car_img, int32_t lanes, int32_t length, int32_t trajectory, int32_t speed);

    int32_t get_score() const;
    int32_t get_elapsed_time() const;
    int32_t get_current_speed() const;
    bool get_game_status() const;

    void move_car_left();
    void move_car_right();

private:
    QPixmap player_car_cache;
    QPixmap fence_cache;
    QPixmap cone_cache;
    QPixmap puddle_cache;
    QPixmap obs_car_cache;

signals:
    void stats_changed();
    void game_has_ended();
};

#endif