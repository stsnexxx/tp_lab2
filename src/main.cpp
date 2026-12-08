#include "list.h"
#include "text.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

static std::string line(const char* prompt) {
    std::cout << prompt;
    std::string value;
    if (!std::getline(std::cin, value))
        throw std::runtime_error("Ввод завершён");
    return value;
}
static int number(const char* prompt) {
    std::istringstream input(line(prompt));
    int n;
    char extra;
    if (!(input >> n) || input >> extra)
        throw std::invalid_argument("Введите одно целое число");
    return n;
}
static void readPerson(SIGN& p) {
    std::cout << "Фамилия имя знак день месяц год (одной строкой): ";
    if (!(std::cin >> p)) throw std::runtime_error("Ввод завершён");
}
static void show(const SignList& list, int month) {
    bool found = false;
    for (int i = 1; i <= list.size(); ++i) {
        const SIGN& p = list.get(i);
        if (month == 0 || p.getBirthday()[1] == month) {
            std::cout << i << ". " << p << '\n';
            found = true;
        }
    }
    if (!found)
        std::cout << (month ? "В этом месяце никто не родился.\n" : "Список пуст.\n");
}
int main() {
    SignList list;
    while (std::cin) {
        std::cout << "\n1 Добавить   2 Изменить   3 Удалить\n"
                     "4 Вывести список   5 Найти по месяцу\n"
                     "6 Обработать текстовый файл   0 Выход\n";
        try {
            switch (number("> ")) {
            case 0: return 0;
            case 1: {
                SIGN p;
                readPerson(p);
                list.add(p);
                break;
            }
            case 2: {
                int n = number("Номер записи: ");
                list.get(n);
                SIGN p;
                readPerson(p);
                list.set(n, p);
                break;
            }
            case 3: list.remove(number("Номер записи: ")); break;
            case 4: show(list, 0); break;
            case 5: {
                int m = number("Месяц (1–12): ");
                if (m < 1 || m > 12)
                    throw std::out_of_range("Номер месяца должен быть от 1 до 12");
                show(list, m);
                break;
            }
            case 6: {
                auto path = line("Путь к файлу UTF-8: ");
                auto word = line("Искомое слово: ");
                countInFile(path, word, std::cout);
                break;
            }
            default: throw std::out_of_range("Нет такого пункта меню");
            }
        } catch (const std::exception& e) {
            std::cout << e.what() << '\n';
        }
    }
}
