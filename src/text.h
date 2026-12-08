#pragma once
#include <iosfwd>
#include <string>

void countInFile(const std::string& path, const std::string& word,
                 std::ostream& out);
