//
// Created by Bryannsss.
//

#ifndef PREDICTOR_H
#define PREDICTOR_H

#include <string>
#include <vector>
#include "Trie.h"

// Completes and predicts text from the sentences it has learned
class Predictor {
public:
    void learn(const std::string &text);

    // The current or the next word, from the two words before it
    std::vector<std::string> predict(const std::string &text, int limit = 3) const;

    // The whole text, with a learned sentence or with a word that follows the previous ones
    std::vector<std::string> complete(const std::string &text, int limit = 3) const;

private:
    struct Context {
        std::string first;
        std::string second;
        std::string word;

        void next();

        void clear();
    };

    Trie sentences;
    Trie words;
    Trie pairs;
    Trie triples;

    static bool is_letter(char c);

    static bool ends_sentence(char c);

    // The last words of the text
    static Context read(const std::string &text);

    void insert(const Context &context);

    std::vector<std::string> predict(const Context &context, int limit) const;

    static void add(const Trie &trie, const std::string &before, const std::string &typed, int limit,
                    std::vector<std::string> &predictions);
};

#endif //PREDICTOR_H
