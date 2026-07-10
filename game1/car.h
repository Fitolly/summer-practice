#ifndef CAR_H
#define CAR_H

#include <QString>
#include <cstdint>

class Car {
private:
    QString image_path;
    int32_t speed;
    int32_t lane;

public:
    Car();
    Car(const QString& path, int32_t initial_speed);
    ~Car();

    QString get_image_path() const;
    void set_image_path(const QString& path);

    int32_t get_speed() const;
    void set_speed(int32_t new_speed);

    int32_t get_lane() const;
    void set_lane(int32_t new_lane);
};

#endif