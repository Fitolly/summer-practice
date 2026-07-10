#include "car.h"
#include <stdexcept>

Car::Car() : image_path("car1.png"), speed(50), lane(1) {}

Car::Car(const QString& path, int32_t initial_speed)
    : image_path(path), speed(initial_speed), lane(1) {}

Car::~Car() {}

QString Car::get_image_path() const { return image_path; }
void Car::set_image_path(const QString& path) { image_path = path; }

int32_t Car::get_speed() const { return speed; }
void Car::set_speed(int32_t new_speed) {
    if (new_speed < 0) {
        throw std::logic_error("Speed cannot be negative");
    }
    speed = new_speed;
}

int32_t Car::get_lane() const { return lane; }
void Car::set_lane(int32_t new_lane) { lane = new_lane; }