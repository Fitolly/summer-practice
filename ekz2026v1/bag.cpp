#include "bag.h"

bool Bag::operator==(const Bag& other) const {
    return std::strcmp(name, other.name) == 0;
}

bool Bag::operator!=(const Bag& other) const {
    return !(*this == other);
}

std::istream& operator>>(std::istream& is, Bag& item) {
    is.getline(item.name, 30);
    is.getline(item.section, 15);
    is >> item.quantity;
    is.ignore();
    return is;
}

std::ostream& operator<<(std::ostream& os, const Bag& item) {
    os << item.name << " " << item.section << " " << item.quantity;
    return os;
}