//
// Created by Bryan on 12/15/2024.
//

#ifndef SUGGESTION_H
#define SUGGESTION_H

#include <string>
#include "Trie.h"

// Console search over a file with one entry per line
class Suggestion {
public:
    explicit Suggestion(const std::string &path);

    void search() const;

private:
    Trie trie;

    bool read_file(const std::string &path);
};

#endif //SUGGESTION_H
