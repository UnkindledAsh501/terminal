#ifndef TERMINAL_H
#define TERMINAL_H

#include "Directory.h"
#include "SingleLineFile.h"

#include <string>
#include <vector>

class Terminal {
private:
    Directory* root;
    Directory* cwd;
    std::vector<std::string> path;

public:
    Terminal();
    ~Terminal();

    void run();

private:
    std::string buildPrompt() const;
    Entry* findInCwd(const std::string& name, bool includeHidden) const;
    void replaceEntryInCwd(Entry* oldEntry, Entry* newEntry);

    void printHelp() const;
    void cmdLs() const;
    void cmdCd(const std::string& name);
    void cmdCat(const std::string& name);
    void cmdTouch(const std::string& name);
    void cmdMkdir(const std::string& name);
    void cmdRm(const std::string& name);
    void cmdRestore(const std::string& name);
    void cmdMv(const std::string& oldName, const std::string& newName);
    void cmdEdit(const std::string& name);
};

#endif
