#include "comp.h"

bool Comp::operator==(const Comp& other) const {
    return std::strcmp(name, other.name) == 0;
}

bool Comp::operator!=(const Comp& other) const {
    return !(*this == other);
}

std::istream& operator>>(std::istream& is, Comp& item) {
    is.getline(item.name, 30);
    is.getline(item.section, 15);
    is >> item.price;
    is.ignore();
    return is;
}

std::ostream& operator<<(std::ostream& os, const Comp& item) {
    os << item.name << " " << item.section << " " << item.price;
    return os;
}