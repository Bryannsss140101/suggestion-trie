//
// Created by Bryannsss.
//

#ifndef PREDICTOR_H
#define PREDICTOR_H

#include <string>
#include <vector>
#include "Trie.h"

// Predicts the current or the next word from the two words before it
class Predictor {
public:
    void learn(const std::string &text);

    std::vector<std::string> predict(const std::string &text, int limit = 3) const;

private:
    struct Context {
        std::string first;
        std::string second;
        std::string word;

        void next();

        void clear();
    };

    Trie words;
    Trie pairs;
    Trie triples;

    static bool is_letter(char c);

    static bool ends_sentence(char c);

    void insert(const Context &context);
};

#endif //PREDICTOR_H
