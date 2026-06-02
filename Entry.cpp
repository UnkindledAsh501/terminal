#include "Entry.h"

#include <iostream>
#include <utility>

Entry::Entry(std::string name_)
    : name(std::move(name_)), hidden(false) {}

Entry::~Entry() = default;

const std::string& Entry::getName() const {
    return name;
}

void Entry::setName(const std::string& newName) {
    name = newName;
}

bool Entry::isHidden() const {
    return hidden;
}

void Entry::hide() {
    hidden = true;
}

void Entry::restore() {
    hidden = false;
}

std::string Entry::displayName() const {
    return name;
}

void Entry::list() {}

void Entry::cat() {
    std::cout << "cat: not a file: " << name << "\n";
}

Entry* Entry::edit() {
    std::cout << "edit: cannot edit this entry: " << name << "\n";
    return this;
}

bool Entry::isDirectory() const {
    return false;
}

Directory* Entry::asDirectory() {
    return nullptr;
}
