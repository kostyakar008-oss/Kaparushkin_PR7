#include <iostream>
#include <map>
#include <cstdlib>
#include <ctime>
#include "check_functions.h"
#include "main_functions.h"

// Обертки для задач (нетипизированные, тип void)
void task1_menu() {
    std::cout << "\n--- Task 1 ---" << std::endl;
    std::cout << "Part A: std::string reference" << std::endl;
    std::string s1;
    std::cout << "Enter a string (English): ";
    std::getline(std::cin, s1);
    std::string uniques = processString(s1);
    std::cout << "Unique characters returned: '" << uniques << "'" << std::endl;
    std::cout << "Original string after modification: '" << s1 << "'" << std::endl;

    std::cout << "\nPart B: char* pointer" << std::endl;
    char s2[1000];
    std::cout << "Enter a string (English): ";
    std::cin.getline(s2, 1000);
    std::string repeats = processString(s2);
    std::cout << "Repeated characters returned: '" << repeats << "'" << std::endl;
    std::cout << "Original array after modification: '" << s2 << "'" << std::endl;
}

void task2_menu() {
    std::cout << "\n--- Task 2 ---" << std::endl;
    std::string s;
    std::cout << "Enter a string (English): ";
    std::getline(std::cin, s);
    
    std::string s_copy = s;
    task2_unique::processString(s);
    std::cout << "Namespace task2_unique result: '" << s << "'" << std::endl;

    task2_repeats::processString(s_copy);
    std::cout << "Namespace task2_repeats result: '" << s_copy << "'" << std::endl;
}

void task3_menu() {
    std::cout << "\n--- Task 3 ---" << std::endl;
    const int SIZE = 10;
    int arrInt[SIZE];
    double arrDouble[SIZE];

    // Заполнение случайными числами
    std::cout << "Integer array: ";
    for (int i = 0; i < SIZE; ++i) {
        arrInt[i] = rand() % 100;
        std::cout << arrInt[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "Double array: ";
    for (int i = 0; i < SIZE; ++i) {
        arrDouble[i] = (rand() % 1000) / 10.0;
        std::cout << arrDouble[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "Enter start index (0 to " << SIZE - 1 << "): ";
    int start = getValidInt(0, SIZE - 1);
    std::cout << "Enter end index (0 to " << SIZE - 1 << "): ";
    int end = getValidInt(0, SIZE - 1);

    double avgInt = getAverageInRange(arrInt, start, end);
    double avgDouble = getAverageInRange(arrDouble, start, end);

    std::cout << "Average in int array: " << avgInt << std::endl;
    std::cout << "Average in double array: " << avgDouble << std::endl;
}

void task4_menu() {
    std::cout << "\n--- Task 4 ---" << std::endl;
    std::string s;
    std::cout << "Enter a string to check for palindrome (English): ";
    std::getline(std::cin, s);

    if (isPalindrome(s)) {
        std::cout << "Yes, it is a palindrome!" << std::endl;
    } else {
        std::cout << "No, it is NOT a palindrome." << std::endl;
    }
}

void task5_menu() {
    std::cout << "\n--- Task 5 ---" << std::endl;
    std::cout << "Enter a number to convert to binary: ";
    int num = getValidInt(0, 1000000);

    std::string result = "";
    
    // Лямбда-функция (переменная с auto, аргумент по значению)
    auto toBinaryLambda = [](int n) {
        if (n == 0) return std::string("0");
        std::string bin = "";
        while (n > 0) {
            bin = (n % 2 == 0 ? "0" : "1") + bin;
            n /= 2;
        }
        return bin;
    };

    // Вызов функции-обертки с передачей лямбды
    convertToBinaryWrapper(num, result, toBinaryLambda);
    
    std::cout << "Binary representation: " << result << std::endl;
}

int main() {
    srand(time(NULL)); // Инициализация генератора случайных чисел
    
    std::map<int, void(*)()> menu;
    menu[1] = task1_menu;
    menu[2] = task2_menu;
    menu[3] = task3_menu;
    menu[4] = task4_menu;
    menu[5] = task5_menu;

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== PRACTICAL WORK 7 (Option 15) ===" << std::endl;
        for (int i = 1; i <= 5; ++i) {
            std::cout << i << ". Task " << i << std::endl;
        }
        std::cout << "0. Exit\nSelection: ";
        choice = getValidInt(0, 5);

        if (choice == 0) {
            std::cout << "Exiting..." << std::endl;
            break;
        }
        menu[choice](); // Запуск нужной задачи через map
    }
    return 0;
}