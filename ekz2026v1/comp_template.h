#ifndef COMP_TEMPLATE_H
#define COMP_TEMPLATE_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include "comp.h"
#include "bag.h"

template <class T>
class COMP {
private:
    char table_title[50];
    int32_t count;
    T* data;
    int32_t capacity;

    void resize();

public:
    COMP();
    explicit COMP(const char* title);
    COMP(const COMP& other);
    ~COMP();

    COMP& operator=(const COMP& other);
    COMP operator+(const COMP& other) const;
    bool operator==(const COMP& other) const;
    bool operator!=(const COMP& other) const;

    T& operator[](int32_t index);
    const T& operator[](int32_t index) const;

    int32_t get_count() const;
    void add(const T& item);
    void remove(int32_t index);
    void clear();

    // Три требуемых метода сортировки
    void sort_bubble(bool ascending);
    void sort_selection(bool ascending);
    void sort_std_sort(bool ascending);

    void print_table() const;
    std::istream& read_from_stream(std::istream& is);
    std::ostream& write_to_stream(std::ostream& os) const;
};

template <class T>
void COMP<T>::resize() {
    capacity = (capacity == 0) ? 4 : capacity * 2;
    T* new_data = new T[capacity];
    for (int32_t i = 0; i < count; ++i) {
        new_data[i] = data[i];
    }
    delete[] data;
    data = new_data;
}

template <class T> COMP<T>::COMP() : count(0), data(nullptr), capacity(0) { std::strcpy(table_title, "Untitled"); }
template <class T> COMP<T>::COMP(const char* title) : count(0), data(nullptr), capacity(0) {
    std::strncpy(table_title, title, 49);
    table_title[49] = '\0';
}

template <class T> COMP<T>::COMP(const COMP& other) : count(other.count), capacity(other.capacity) {
    data = new T[capacity];
    for (int32_t i = 0; i < count; ++i) data[i] = other.data[i];
    std::strcpy(table_title, other.table_title);
}
template <class T> COMP<T>::~COMP() { delete[] data; }

template <class T> COMP<T>& COMP<T>::operator=(const COMP& other) {
    if (this != &other) {
        delete[] data;
        count = other.count;
        capacity = other.capacity;
        data = new T[capacity];
        for (int32_t i = 0; i < count; ++i) data[i] = other.data[i];
        std::strcpy(table_title, other.table_title);
    }
    return *this;
}

template <class T> COMP<T> COMP<T>::operator+(const COMP& other) const {
    COMP result(table_title);
    for (int32_t i = 0; i < count; ++i) result.add(data[i]);
    for (int32_t i = 0; i < other.count; ++i) result.add(other.data[i]);
    return result;
}

template <class T> T& COMP<T>::operator[](int32_t index) { return data[index]; }
template <class T> const T& COMP<T>::operator[](int32_t index) const { return data[index]; }
template <class T> int32_t COMP<T>::get_count() const { return count; }
template <class T> void COMP<T>::clear() { count = 0; }

template <class T>
void COMP<T>::add(const T& item) {
    if (count >= capacity) resize();
    data[count++] = item;
}

template <class T>
void COMP<T>::remove(int32_t index) {
    if (index < 0 || index >= count) return;
    for (int32_t i = index; i < count - 1; ++i) {
        data[i] = data[i + 1];
    }
    count--;
}

// 1. Сортировка пузырьком
template <class T>
void COMP<T>::sort_bubble(bool ascending) {
    for (int32_t i = 0; i < count - 1; ++i) {
        for (int32_t j = 0; j < count - i - 1; ++j) {
            bool condition = ascending ? (std::strcmp(data[j].name, data[j + 1].name) > 0)
                                       : (std::strcmp(data[j].name, data[j + 1].name) < 0);
            if (condition) {
                std::swap(data[j], data[j + 1]);
            }
        }
    }
}

// 2. Сортировка выбором
template <class T>
void COMP<T>::sort_selection(bool ascending) {
    for (int32_t i = 0; i < count - 1; ++i) {
        int32_t target_idx = i;
        for (int32_t j = i + 1; j < count; ++j) {
            bool condition = ascending ? (std::strcmp(data[j].name, data[target_idx].name) < 0)
                                       : (std::strcmp(data[j].name, data[target_idx].name) > 0);
            if (condition) target_idx = j;
        }
        if (target_idx != i) {
            std::swap(data[i], data[target_idx]);
        }
    }
}

// 3. Встроенная сортировка std::sort
template <class T>
void COMP<T>::sort_std_sort(bool ascending) {
    std::sort(data, data + count, [ascending](const T& a, const T& b) {
        return ascending ? (std::strcmp(a.name, b.name) < 0) : (std::strcmp(a.name, b.name) > 0);
    });
}

template <class T>
std::istream& COMP<T>::read_from_stream(std::istream& is) {
    T item;
    while (is >> item) { add(item); }
    is.clear();
    return is;
}

template <class T>
std::ostream& COMP<T>::write_to_stream(std::ostream& os) const {
    for (int32_t i = 0; i < count; ++i) {
        const T& item = data[i];
        os << item << "\n";
    }
    return os;
}

#endif