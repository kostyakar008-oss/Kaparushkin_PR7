#ifndef MAIN_FUNCTIONS_H
#define MAIN_FUNCTIONS_H

#include <string>
#include <cstring>

// ================= ЗАДАНИЕ 1 =================
// Перегрузка 1: Работает с std::string по ссылке. 
// Возвращает уникальные символы, из исходной строки их удаляет.
std::string processString(std::string& str) {
    std::string uniques = "";
    std::string remaining = "";
    
    for (size_t i = 0; i < str.length(); ++i) {
        bool isUnique = true;
        for (size_t j = 0; j < str.length(); ++j) {
            if (i != j && str[i] == str[j]) {
                isUnique = false;
                break;
            }
        }
        if (isUnique) uniques += str[i];
        else remaining += str[i];
    }
    str = remaining; // Изменяем исходную строку
    return uniques;
}

// Перегрузка 2: Работает с char* по указателю. 
// Возвращает повторяющиеся символы (по одному разу), из исходной удаляет их.
std::string processString(char* str) {
    std::string repeats = "";
    std::string remaining = "";
    int len = std::strlen(str);
    
    for (int i = 0; i < len; ++i) {
        bool isRepeat = false;
        for (int j = 0; j < len; ++j) {
            if (i != j && str[i] == str[j]) {
                isRepeat = true;
                break;
            }
        }
        if (isRepeat) {
            // Добавляем в строку repeats только если символа там еще нет
            bool alreadyAdded = false;
            for (size_t k = 0; k < repeats.length(); ++k) {
                if (repeats[k] == str[i]) {
                    alreadyAdded = true;
                    break;
                }
            }
            if (!alreadyAdded) repeats += str[i];
        } else {
            remaining += str[i];
        }
    }
    std::strcpy(str, remaining.c_str()); // Перезаписываем массив char
    return repeats;
}

// ================= ЗАДАНИЕ 2 =================
// Пространство имен 1
namespace task2_unique {
    void processString(std::string& str) {
        std::string uniques = "";
        for (size_t i = 0; i < str.length(); ++i) {
            bool isUnique = true;
            for (size_t j = 0; j < str.length(); ++j) {
                if (i != j && str[i] == str[j]) {
                    isUnique = false;
                    break;
                }
            }
            if (isUnique) uniques += str[i];
        }
        str = uniques; // Заменяем исходную строку на строку уникальных
    }
}

// Пространство имен 2
namespace task2_repeats {
    void processString(std::string& str) {
        std::string repeats = "";
        for (size_t i = 0; i < str.length(); ++i) {
            bool isRepeat = false;
            for (size_t j = 0; j < str.length(); ++j) {
                if (i != j && str[i] == str[j]) {
                    isRepeat = true;
                    break;
                }
            }
            if (isRepeat) {
                bool alreadyAdded = false;
                for (size_t k = 0; k < repeats.length(); ++k) {
                    if (repeats[k] == str[i]) alreadyAdded = true;
                }
                if (!alreadyAdded) repeats += str[i];
            }
        }
        str = repeats; // Заменяем исходную строку на повторяющиеся
    }
}

// ================= ЗАДАНИЕ 3 =================
// Шаблонная функция. T может быть int, double, float и т.д.
template <typename T>
double getAverageInRange(T arr[], int start, int end) {
    if (start > end) { // Защита от перепутанных индексов
        int temp = start;
        start = end;
        end = temp;
    }
    double sum = 0;
    int count = 0;
    for (int i = start; i <= end; ++i) {
        sum += arr[i];
        count++;
    }
    if (count == 0) return 0;
    return sum / count;
}

// ================= ЗАДАНИЕ 4 =================
// Рекурсивная функция. Передача строки по значению.
bool isPalindrome(std::string str) {
    // Базовый случай: если осталась 1 буква или меньше - это палиндром
    if (str.length() <= 1) return true;
    
    // Если крайние символы не равны - не палиндром
    if (str[0] != str[str.length() - 1]) return false;
    
    // Рекурсивный вызов: отрезаем первый и последний символ
    return isPalindrome(str.substr(1, str.length() - 2));
}

// ================= ЗАДАНИЕ 5 =================
// Внешняя функция, принимающая изменяемый параметр по ссылке (result) 
// и лямбда-функцию как шаблонный параметр (Func)
template <typename Func>
void convertToBinaryWrapper(int number, std::string& result, Func lambda) {
    result = lambda(number); // Вызов лямбды внутри функции
}

#endif