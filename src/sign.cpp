#include "sign.h"
#include <algorithm>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>

static const char* const signs[] = {
    "Близнецы", "Весы", "Водолей", "Дева", "Козерог", "Лев",
    "Овен", "Рак", "Рыбы", "Скорпион", "Стрелец", "Телец"
};

SIGN::SIGN() {
    std::cout << "[SIGN] конструктор без параметров\n";
}
SIGN::SIGN(const std::string& last, const std::string& first,
           const std::string& sign, int d, int m, int y) {
    setSurname(last);
    setName(first);
    setZodiac(sign);
    setBirthday(d, m, y);
    std::cout << "[SIGN] конструктор с параметрами: " << surname << '\n';
}
SIGN::SIGN(const SIGN& p)
    : surname(p.surname), name(p.name), zodiac(p.zodiac) {
    std::copy_n(p.birthday, 3, birthday);
    std::cout << "[SIGN] конструктор копирования: " << surname << '\n';
}
SIGN::~SIGN() {
    std::cout << "[SIGN] деструктор: " << surname << '\n';
}

const std::string& SIGN::getSurname() const { return surname; }
const std::string& SIGN::getName() const { return name; }
const char* SIGN::getZodiac() const { return signs[zodiac]; }
const int* SIGN::getBirthday() const { return birthday; }

void SIGN::setSurname(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Пустая фамилия");
    surname = value;
}
void SIGN::setName(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Пустое имя");
    name = value;
}
void SIGN::setZodiac(const std::string& value) {
    auto pos = std::find(std::begin(signs), std::end(signs), value);
    if (pos == std::end(signs))
        throw std::invalid_argument("Введите название знака с заглавной буквы");
    zodiac = static_cast<int>(pos - std::begin(signs));
}
void SIGN::setBirthday(int d, int m, int y) {
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[1] = 29;
    if (y < 1 || m < 1 || m > 12 || d < 1 || d > days[m - 1])
        throw std::invalid_argument("Такой даты нет в календаре");
    birthday[0] = d;
    birthday[1] = m;
    birthday[2] = y;
}
bool SIGN::operator<(const SIGN& other) const {
    return zodiac < other.zodiac;
}

std::istream& operator>>(std::istream& in, SIGN& person) {
    std::string line, last, first, sign, extra;
    int d, m, y;
    if (!std::getline(in, line)) return in;
    std::istringstream fields(line);
    if (!(fields >> last >> first >> sign >> d >> m >> y) || fields >> extra)
        throw std::invalid_argument("Нужны фамилия, имя, знак, день, месяц и год");
    person = SIGN(last, first, sign, d, m, y);
    return in;
}
std::ostream& operator<<(std::ostream& out, const SIGN& person) {
    const int* date = person.getBirthday();
    return out << person.getSurname() << ' ' << person.getName() << ", "
               << person.getZodiac() << ", " << date[0] << '.' << date[1]
               << '.' << date[2];
}
