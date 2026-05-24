#ifndef CHECK_FUNCTIONS_H
#define CHECK_FUNCTIONS_H

#include <iostream>
#include <limits>

// Очистка буфера (полезно при ошибках ввода)
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Функция валидации: запрашивает число, пока оно не попадет в диапазон [min_val, max_val]
int getValidInt(int min_val, int max_val) {
    int val;
    while (true) {
        if (std::cin >> val && val >= min_val && val <= max_val) {
            clearInput(); // Очищаем \n после успешного ввода
            return val;
        }
        std::cout << "Invalid input. Please enter a number between " << min_val << " and " << max_val << ": ";
        clearInput();
    }
}

#endif