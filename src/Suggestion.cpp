//
// Created by Bryan on 12/15/2024.
//

#include <fstream>
#include <iostream>
#include <stdexcept>
#include "Suggestion.h"

Suggestion::Suggestion(const std::string &path) {
    if (!read_file(path))
        throw std::runtime_error("File not found: " + path);
}

bool Suggestion::read_file(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open())
        return false;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        trie.insert(line);
    }
    return true;
}

void Suggestion::search() const {
    std::string prefix;
    while (std::cout << "Enter your word: " && std::getline(std::cin, prefix) && !prefix.empty()) {
        const auto suggestions = trie.suggest(prefix);

        if (suggestions.empty())
            std::cout << "No results were found for your search (" << prefix << ")\n";
        else
            for (const auto &e: suggestions)
                std::cout << "|--------------> " << e << "\n";
    }
}
