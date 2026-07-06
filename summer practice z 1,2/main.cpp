#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstdint>
#include "array_sorter.h"

// Функция вывода элементов динамического массива в консоль
void display_array(const std::vector<int32_t>& array_data) {
    for (int32_t element : array_data) {
        std::cout << element << " ";
    }
    std::cout << "\n";
}

int main() {
    try {
        int32_t element_count = 0;
        std::cout << "Enter the number of elements in the array: ";
        if (!(std::cin >> element_count) || element_count <= 0) {
            throw std::runtime_error("Invalid array size entered.");
        }

        std::vector<int32_t> user_array(element_count);
        std::cout << "Enter " << element_count << " integers:\n";
        for (int32_t i = 0; i < element_count; ++i) {
            if (!(std::cin >> user_array[i])) {
                throw std::runtime_error("Invalid element input dynamic array.");
            }
        }

        std::cout << "Select sorting algorithm:\n";
        std::cout << "1. Bubble Sort\n";
        std::cout << "2. Insertion Sort\n";
        std::cout << "3. Selection Sort\n";
        std::cout << "Your choice: ";

        int32_t user_choice = 0;
        if (!(std::cin >> user_choice)) {
            throw std::runtime_error("Invalid menu choice selection.");
        }

        ArraySorter sorter;

        // Выбор алгоритма и обработка исключений логики
        switch (user_choice) {
        case 1:
            sorter.bubble_sort(user_array);
            break;
        case 2:
            sorter.insertion_sort(user_array);
            break;
        case 3:
            sorter.selection_sort(user_array);
            break;
        default:
            throw std::logic_error("Error: Non-existent sorting menu option chosen.");
        }

        std::cout << "Sorted array:\n";
        display_array(user_array);

    }
    catch (const std::logic_error& error) {
        // Перехват логических ошибок (выбор неверного пункта меню, пустой массив)
        std::cerr << "Logic error caught: " << error.what() << std::endl;
        return 1;
    }
    catch (const std::runtime_error& error) {
        // Перехват ошибок ввода-вывода данных из стандартного потока
        std::cerr << "Runtime error caught: " << error.what() << std::endl;
        return 1;
    }
    catch (const std::exception& error) {
        std::cerr << "General standard exception caught: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}