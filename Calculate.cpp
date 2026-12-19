#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
#include <cmath>

class Calculator {
public:
    double evaluate(const std::string& expr) {
        src = expr;
        pos = 0;
        double value = parseExpression();
        skipSpaces();
        if (pos != src.size())
            throw std::runtime_error("Лишние символы в выражении");
        return value;
    }

private:
    std::string src;
    size_t pos = 0;

    void skipSpaces() {
        while (pos < src.size() && std::isspace(static_cast<unsigned char>(src[pos])))
            ++pos;
    }

    bool match(char c) {
        skipSpaces();
        if (pos < src.size() && src[pos] == c) {
            ++pos;
            return true;
        }
        return false;
    }

    // expression = term (('+' | '-') term)*
    double parseExpression() {
        double value = parseTerm();
        while (true) {
            if (match('+'))      value += parseTerm();
            else if (match('-')) value -= parseTerm();
            else break;
        }
        return value;
    }

    // term = factor (('*' | '/') factor)*
    double parseTerm() {
        double value = parseFactor();
        while (true) {
            if (match('*')) {
                value *= parseFactor();
            }
            else if (match('/')) {
                double divisor = parseFactor();
                if (divisor == 0.0)
                    throw std::runtime_error("Деление на ноль");
                value /= divisor;
            }
            else {
                break;
            }
        }
        return value;
    }

    // factor = ('+' | '-') factor | number | '(' expression ')' | factor '^' factor
    double parseFactor() {
        if (match('+')) return parseFactor();
        if (match('-')) return -parseFactor();

        double value;
        skipSpaces();
        if (match('(')) {
            value = parseExpression();
            if (!match(')'))
                throw std::runtime_error("Не хватает закрывающей скобки");
        }
        else if (pos < src.size() &&
            (std::isdigit(static_cast<unsigned char>(src[pos])) || src[pos] == '.')) {
            value = parseNumber();
        }
        else {
            throw std::runtime_error("Ожидалось число или '('");
        }

        // Степень: правоассоциативная, 2^3^2 = 2^(3^2)
        skipSpaces();
        if (pos < src.size() && src[pos] == '^') {
            ++pos;
            value = std::pow(value, parseFactor());
        }
        return value;
    }

    double parseNumber() {
        skipSpaces();
        size_t start = pos;
        bool hasDigit = false;

        while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) {
            ++pos;
            hasDigit = true;
        }
        if (pos < src.size() && src[pos] == '.') {
            ++pos;
            while (pos < src.size() && std::isdigit(static_cast<unsigned char>(src[pos]))) {
                ++pos;
                hasDigit = true;
            }
        }
        if (!hasDigit)
            throw std::runtime_error("Некорректное число");

        return std::stod(src.substr(start, pos - start));
    }
};

int main() {

    system("chcp 1251");
    system("cls");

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
