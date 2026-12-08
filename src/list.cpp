#include "list.h"
#include <iostream>
#include <stdexcept>
#include <utility>

SignList::SignList() {
    std::cout << "[SignList] конструктор без параметров\n";
}
SignList::SignList(const SIGN& first) {
    add(first);
    std::cout << "[SignList] конструктор с параметром\n";
}
SignList::SignList(const SignList& other) {
    rows = std::make_unique<Row[]>(other.count);
    for (int i = 0; i < other.count; ++i)
        rows[i] = std::make_unique<SIGN>(*other.rows[i]);
    count = other.count;
    std::cout << "[SignList] конструктор копирования\n";
}
SignList& SignList::operator=(SignList other) {
    rows.swap(other.rows);
    std::swap(count, other.count);
    return *this;
}
SignList::~SignList() {
    std::cout << "[SignList] деструктор, записей: " << count << '\n';
}
int SignList::size() const { return count; }
int SignList::index(int number) const {
    if (number < 1 || number > count)
        throw std::out_of_range("Записи с таким номером нет");
    return number - 1;
}
const SIGN& SignList::get(int number) const { return *rows[index(number)]; }

// Свободная ячейка находится в конце массива.
void SignList::insert(Row row) {
    int pos = count;
    while (pos > 0 && *row < *rows[pos - 1]) {
        rows[pos] = std::move(rows[pos - 1]);
        --pos;
    }
    rows[pos] = std::move(row);
    ++count;
}
void SignList::add(const SIGN& person) {
    auto copy = std::make_unique<SIGN>(person);
    auto larger = std::make_unique<Row[]>(count + 1);
    for (int i = 0; i < count; ++i) larger[i] = std::move(rows[i]);
    rows = std::move(larger);
    insert(std::move(copy));
}
void SignList::remove(int number) {
    int pos = index(number);
    for (int i = pos; i + 1 < count; ++i)
        rows[i] = std::move(rows[i + 1]);
    rows[--count].reset();
}
void SignList::set(int number, const SIGN& person) {
    auto copy = std::make_unique<SIGN>(person);
    remove(number);
    insert(std::move(copy));
}
