#pragma once
#include <iosfwd>
#include <string>

class SIGN {
    std::string surname, name;
    int zodiac = 0;
    int birthday[3] = {1, 1, 2000};

public:
    SIGN();
    SIGN(const std::string& last, const std::string& first,
         const std::string& sign, int day, int month, int year);
    SIGN(const SIGN& other);
    SIGN& operator=(const SIGN&) = default;
    ~SIGN();

    const std::string& getSurname() const;
    const std::string& getName() const;
    const char* getZodiac() const;
    const int* getBirthday() const;
    void setSurname(const std::string& value);
    void setName(const std::string& value);
    void setZodiac(const std::string& value);
    void setBirthday(int day, int month, int year);
    bool operator<(const SIGN& other) const;
};

std::istream& operator>>(std::istream& in, SIGN& person);
std::ostream& operator<<(std::ostream& out, const SIGN& person);
