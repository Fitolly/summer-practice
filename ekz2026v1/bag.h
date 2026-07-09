#ifndef BAG_H
#define BAG_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cstdint>
//структура с количеством
struct Bag {
    char name[30];
    char section[15];
    int32_t quantity;

    bool operator==(const Bag& other) const;
    bool operator!=(const Bag& other) const;
};

std::istream& operator>>(std::istream& is, Bag& item);
std::ostream& operator<<(std::ostream& os, const Bag& item);

#endif