#ifndef COMP_H
#define COMP_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cstdint>
//струткра с ценой
struct Comp {
    char name[30];
    char section[15];
    int32_t price;

    bool operator==(const Comp& other) const;
    bool operator!=(const Comp& other) const;
};

std::istream& operator>>(std::istream& is, Comp& item);
std::ostream& operator<<(std::ostream& os, const Comp& item);

#endif