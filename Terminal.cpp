#include "Terminal.h"

#include "MultiLineFile.h"

#include <iostream>
#include <sstream>

Terminal::Terminal()
    : root(new Directory("/", nullptr)), cwd(root) {}

Terminal::~Terminal() {
    delete root;
}

// Строит строку приглашения, отражающую текущий путь.
std::string Terminal::buildPrompt() const {
    std::string prompt = "/";
    for (const auto& part : path) {
        prompt += part + "/";
    }
    return prompt + "> ";
}

Entry* Terminal::findInCwd(const std::string& name, bool includeHidden) const {
    return cwd->find(name, includeHidden);
}

void Terminal::replaceEntryInCwd(Entry* oldEntry, Entry* newEntry) {
    auto& children = cwd->getChildren();
    for (Entry*& child : children) {
        if (child == oldEntry) {
            child = newEntry;
            delete oldEntry;
            return;
        }
    }
    // Если не нашли — не должно произойти, но на всякий случай чистим.
    delete newEntry;
}

// Главный цикл терминала.
void Terminal::run() {
    std::string line;
    while (true) {
        std::cout << buildPrompt();
        if (!std::getline(std::cin, line)) {
            break;
        }

        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "help") {
            printHelp();
        } else if (cmd == "exit") {
            break;
        } else if (cmd == "ls") {
            cmdLs();
        } else if (cmd == "cd") {
            std::string arg;
            iss >> arg;
            cmdCd(arg);
        } else if (cmd == "cat") {
            std::string arg;
            iss >> arg;
            cmdCat(arg);
        } else if (cmd == "touch") {
            std::string arg;
            iss >> arg;
            cmdTouch(arg);
        } else if (cmd == "mkdir") {
            std::string arg;
            iss >> arg;
            cmdMkdir(arg);
        } else if (cmd == "rm") {
            std::string arg;
            iss >> arg;
            cmdRm(arg);
        } else if (cmd == "restore") {
            std::string arg;
            iss >> arg;
            cmdRestore(arg);
        } else if (cmd == "mv") {
            std::string oldName, newName;
            iss >> oldName >> newName;
            cmdMv(oldName, newName);
        } else if (cmd == "edit") {
            std::string arg;
            iss >> arg;
            cmdEdit(arg);
        } else {
            std::cout << "Unknown command: " << cmd << "\n";
            std::cout << "Type 'help' for a list of commands.\n";
        }
    }
}

void Terminal::printHelp() const {
    std::cout
        << "Available commands:\n"
        << "  help              - show this help\n"
        << "  exit              - quit the terminal\n"
        << "  ls                - list current directory\n"
        << "  cd <name|..|/>    - change directory\n"
        << "  cat <name>        - show file content\n"
        << "  touch <name>      - create a new file\n"
        << "  mkdir <name>      - create a new directory\n"
        << "  rm <name>         - soft-delete (hide) an entry\n"
        << "  restore <name>    - restore a hidden entry\n"
        << "  mv <old> <new>    - rename an entry\n"
        << "  edit <name>       - edit file content\n";
}

void Terminal::cmdLs() const {
    cwd->list();
}

void Terminal::cmdCd(const std::string& name) {
    if (name.empty()) {
        std::cout << "cd: missing argument\n";
        return;
    }

    if (name == "/") {
        cwd = root;
        path.clear();
        return;
    }

    if (name == "..") {
        if (cwd == root) {
            std::cout << "cd: already at root\n";
            return;
        }
        cwd = cwd->getParent();
        if (!path.empty()) {
            path.pop_back();
        }
        return;
    }

    Entry* entry = findInCwd(name, false);
    if (!entry) {
        std::cout << "cd: no such directory: " << name << "\n";
        return;
    }

    Directory* dir = entry->asDirectory();
    if (!dir) {
        std::cout << "cd: not a directory: " << name << "\n";
        return;
    }

    cwd = dir;
    path.push_back(name);
}

void Terminal::cmdCat(const std::string& name) {
    if (name.empty()) {
        std::cout << "cat: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, false);
    if (!entry) {
        std::cout << "cat: no such file: " << name << "\n";
        return;
    }

    entry->cat();
}

void Terminal::cmdTouch(const std::string& name) {
    if (name.empty()) {
        std::cout << "touch: missing argument\n";
        return;
    }

    if (findInCwd(name, true) != nullptr) {
        std::cout << "touch: entry already exists: " << name << "\n";
        return;
    }

    // Создаём файл с неопределённым типом (typeResolved = false).
    // Тип определится при первом edit.
    cwd->addEntry(new SingleLineFile(name, "", false, false));
}

void Terminal::cmdMkdir(const std::string& name) {
    if (name.empty()) {
        std::cout << "mkdir: missing argument\n";
        return;
    }

    if (findInCwd(name, true) != nullptr) {
        std::cout << "mkdir: entry already exists: " << name << "\n";
        return;
    }

    cwd->addEntry(new Directory(name, cwd));
}

void Terminal::cmdRm(const std::string& name) {
    if (name.empty()) {
        std::cout << "rm: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, false);
    if (!entry) {
        std::cout << "rm: no such entry: " << name << "\n";
        return;
    }

    entry->hide();
}

void Terminal::cmdRestore(const std::string& name) {
    if (name.empty()) {
        std::cout << "restore: missing argument\n";
        return;
    }

    // Ищем с includeHidden = true, чтобы найти скрытые сущности.
    Entry* entry = findInCwd(name, true);
    if (!entry) {
        std::cout << "restore: no such entry: " << name << "\n";
        return;
    }

    if (!entry->isHidden()) {
        std::cout << "restore: entry is not hidden: " << name << "\n";
        return;
    }

    entry->restore();
}

void Terminal::cmdMv(const std::string& oldName, const std::string& newName) {
    if (oldName.empty() || newName.empty()) {
        std::cout << "mv: usage: mv <oldName> <newName>\n";
        return;
    }

    Entry* entry = findInCwd(oldName, true);
    if (!entry) {
        std::cout << "mv: no such entry: " << oldName << "\n";
        return;
    }

    Entry* existing = findInCwd(newName, true);
    if (existing != nullptr && existing != entry) {
        std::cout << "mv: destination already exists: " << newName << "\n";
        return;
    }

    entry->setName(newName);
}

void Terminal::cmdEdit(const std::string& name) {
    if (name.empty()) {
        std::cout << "edit: missing argument\n";
        return;
    }

    Entry* entry = findInCwd(name, false);
    if (!entry) {
        std::cout << "edit: no such file: " << name << "\n";
        return;
    }

    // Полиморфный вызов edit():
    // - Directory вернёт this и выведет ошибку
    // - SingleLineFile может вернуть новый MultiLineFile (замена типа)
    // - MultiLineFile вернёт this
    Entry* replacement = entry->edit();
    if (replacement != entry) {
        replaceEntryInCwd(entry, replacement);
    }
}
