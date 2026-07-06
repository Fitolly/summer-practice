#ifndef ARRAY_SORTER_H
#define ARRAY_SORTER_H

#include <vector>
#include <cstdint>

// Класс, реализующий три алгоритма сортировки одномерного массива
class ArraySorter {
private:
    // Вспомогательная функция для обмена элементов
    void swap_elements(int32_t& first, int32_t& second);

public:
    ArraySorter() = default;
    ~ArraySorter() = default;

    // Алгоритмы сортировки
    void bubble_sort(std::vector<int32_t>& array_data);
    void insertion_sort(std::vector<int32_t>& array_data);
    void selection_sort(std::vector<int32_t>& array_data);
};

#endif // ARRAY_SORTER_H