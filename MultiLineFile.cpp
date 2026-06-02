#include "MultiLineFile.h"

#include <iostream>
#include <utility>

MultiLineFile::MultiLineFile(std::string name_, std::vector<std::string> lines_, bool hidden_)
    : Entry(std::move(name_)), lines(std::move(lines_)) {
    hidden = hidden_;
}

void MultiLineFile::cat() {
    if (lines.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (const auto& line : lines) {
        std::cout << line << "\n";
    }
}

Entry* MultiLineFile::edit() {
    std::cout << "Enter text (end with '.' on a new line):\n";
    lines.clear();
    while (true) {
        std::string line;
        std::getline(std::cin, line);
        if (line == ".") {
            break;
        }
        lines.push_back(std::move(line));
    }
    return this;
}
