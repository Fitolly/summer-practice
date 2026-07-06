#include "array_sorter.h"
#include <stdexcept>

void ArraySorter::swap_elements(int32_t& first, int32_t& second) {
    int32_t temporary = first;
    first = second;
    second = temporary;
}

// Реализация сортировки пузырьком
void ArraySorter::bubble_sort(std::vector<int32_t>& array_data) {
    if (array_data.empty()) {
        throw std::logic_error("Cannot sort an empty vector.");
    }

    size_t array_size = array_data.size();
    for (size_t i = 0; i < array_size - 1; ++i) {
        for (size_t j = 0; j < array_size - i - 1; ++j) {
            if (array_data[j] > array_data[j + 1]) {
                swap_elements(array_data[j], array_data[j + 1]);
            }
        }
    }
}

// Реализация сортировки вставками
void ArraySorter::insertion_sort(std::vector<int32_t>& array_data) {
    if (array_data.empty()) {
        throw std::logic_error("Cannot sort an empty vector.");
    }

    size_t array_size = array_data.size();
    for (size_t i = 1; i < array_size; ++i) {
        int32_t key_element = array_data[i];
        int32_t j = static_cast<int32_t>(i) - 1;

        while (j >= 0 && array_data[j] > key_element) {
            array_data[j + 1] = array_data[j];
            --j;
        }
        array_data[j + 1] = key_element;
    }
}

// Реализация сортировки выбором
void ArraySorter::selection_sort(std::vector<int32_t>& array_data) {
    if (array_data.empty()) {
        throw std::logic_error("Cannot sort an empty vector.");
    }

    size_t array_size = array_data.size();
    for (size_t i = 0; i < array_size - 1; ++i) {
        size_t minimum_index = i;
        for (size_t j = i + 1; j < array_size; ++j) {
            if (array_data[j] < array_data[minimum_index]) {
                minimum_index = j;
            }
        }
        if (minimum_index != i) {
            swap_elements(array_data[i], array_data[minimum_index]);
        }
    }
}