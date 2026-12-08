#pragma once
#include "sign.h"
#include <memory>

class SignList {
    using Row = std::unique_ptr<SIGN>;
    std::unique_ptr<Row[]> rows;
    int count = 0;
    int index(int number) const;
    void insert(Row row);

public:
    SignList();
    explicit SignList(const SIGN& first);
    SignList(const SignList& other);
    SignList& operator=(SignList other);
    ~SignList();
    int size() const;
    const SIGN& get(int number) const;
    void add(const SIGN& person);
    void set(int number, const SIGN& person);
    void remove(int number);
};
