#include "Calculator.h"

#include <iostream>
#include <string>
#include <exception>

int main() {

    setlocale(LC_ALL, "Russian");

    std::cout << "Калькулятор выражений: + - * / ^ и скобки.\n"
        << "Пример: 2 + 3 * (4 - 1) ^ 2\n"
        << "Введите 'q' для выхода.\n";

    Calculator calc;
    std::string line;

    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "q" || line == "quit" || line == "exit") break;
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) continue;

        try {
            double result = calc.evaluate(line);
            std::cout << "= " << result << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}

