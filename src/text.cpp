#include "text.h"
#include <codecvt>
#include <fstream>
#include <locale>
#include <sstream>
#include <stdexcept>

using Utf8 = std::wstring_convert<std::codecvt_utf8<wchar_t>>;
static bool letter(wchar_t c) {
    return (c >= L'а' && c <= L'я') || (c >= L'А' && c <= L'Я')
        || c == L'ё' || c == L'Ё' || (c >= L'a' && c <= L'z')
        || (c >= L'A' && c <= L'Z');
}
static wchar_t lower(wchar_t c) {
    if (c >= L'А' && c <= L'Я') return c - L'А' + L'а';
    if (c >= L'A' && c <= L'Z') return c - L'A' + L'a';
    return c == L'Ё' ? L'ё' : c;
}
static bool ending(wchar_t c) {
    return c == L'.' || c == L'!' || c == L'?' || c == L'…';
}
static bool closing(wchar_t c) {
    return c == L'»' || c == L'”' || c == L'"' || c == L')';
}
static void printSentence(const std::wstring& text, const std::wstring& key,
                          Utf8& utf, std::ostream& out) {
    auto words = text;
    for (auto& c : words) c = letter(c) ? lower(c) : L' ';
    std::wistringstream input(words);
    int count = 0;
    for (std::wstring word; input >> word;)
        if (word == key) ++count;
    out << utf.to_bytes(text) << " [" << count << "]\n";
}
void countInFile(const std::string& path, const std::string& word,
                 std::ostream& out) {
    Utf8 utf;
    try {
        auto key = utf.from_bytes(word);
        if (key.empty())
            throw std::invalid_argument("Введите слово");
        for (auto& c : key) {
            if (!letter(c))
                throw std::invalid_argument("Введите одно слово из букв");
            c = lower(c);
        }
        std::ifstream file(path, std::ios::binary);
        if (!file) throw std::runtime_error("Не удалось открыть файл: " + path);
        std::string bytes, part;
        while (std::getline(file, part)) {
            bytes += part;
            if (!file.eof()) bytes += '\n';
        }
        if (file.bad() || !file.eof())
            throw std::runtime_error("Ошибка чтения файла");
        auto text = utf.from_bytes(bytes);
        if (utf.converted() != bytes.size())
            throw std::runtime_error("Незавершённый символ UTF-8");
        if (!text.empty() && text.front() == 0xfeff) text.erase(0, 1);
        std::size_t pos = 0;
        bool printed = false;
        while ((pos = text.find_first_not_of(L" \t\n\r", pos)) != text.npos) {
            auto start = pos;
            while (pos < text.size() && !ending(text[pos])) ++pos;
            while (pos < text.size() && ending(text[pos])) ++pos;
            while (pos < text.size() && closing(text[pos])) ++pos;
            auto end = text.find_last_not_of(L" \t\r\n", pos - 1);
            printSentence(text.substr(start, end - start + 1), key, utf, out);
            printed = true;
        }
        if (!printed) out << "В файле нет предложений.\n";
    } catch (const std::range_error&) {
        throw std::runtime_error("Требуется текст в кодировке UTF-8");
    }
}
