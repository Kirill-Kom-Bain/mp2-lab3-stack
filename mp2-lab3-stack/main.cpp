#include "stack.h"
#include "Calculator.h"
#include "Token.h"
#include "Cont.h"
#include <locale.h>
#include <iostream>
#include <cmath>
#include <string>
#include <limits>

double ask_var_value(const std::string& name) {
	double val = 0.0;
	std::cout << "Введите значение " << name << ": ";

	while (!(std::cin >> val)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Неверно, введите число заново: ";
	}

	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return val;
}

int main() {
	setlocale(LC_ALL, "rus");
	std::setlocale(LC_NUMERIC, "C");

	std::string expr;
	std::string cmd;

	while (true) {
		std::cout << "\nВведите выражение: ";
		if (!std::getline(std::cin, expr)) {
			break;
		}

		if (expr.empty()) {
			continue;
		}

		try {
			Calculator c(expr);
			c.infix_to_cont();
			double res = c.Calc(ask_var_value);
			std::cout << "Результат: " << res << "\n";
		}
		catch (const char* err) {
			std::cout << "Ошибка: " << err << "\n";
		}

		std::cout << "Введите \"exit\" для выхода или любой другой символ для продолжения: ";
		if (!std::getline(std::cin, cmd) || cmd == "exit") {
			break;
		}
	}

	return 0;
}