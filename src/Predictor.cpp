//
// Created by Bryannsss.
//

#include <algorithm>
#include "Predictor.h"

void Predictor::learn(const std::string &text) {
    Context context;
    for (const char c: text) {
        if (is_letter(c)) {
            context.word.push_back(c);
            continue;
        }
        insert(context);
        context.next();
        if (ends_sentence(c))
            context.clear();
    }
    insert(context);
}

std::vector<std::string> Predictor::predict(const std::string &text, const int limit) const {
    Context context;
    for (const char c: text) {
        if (is_letter(c)) {
            context.word.push_back(c);
            continue;
        }
        context.next();
        if (ends_sentence(c))
            context.clear();
    }

    std::vector<std::string> predictions;
    const auto add = [&](const Trie &trie, const std::string &before) {
        // Extra results cover the ones that are repeated or already typed
        for (const std::string &phrase: trie.suggest(before + context.word, 2 * limit + 1)) {
            const std::string word = phrase.substr(before.size());
            if (static_cast<int>(predictions.size()) < limit && word.size() > context.word.size()
                && std::find(predictions.begin(), predictions.end(), word) == predictions.end())
                predictions.push_back(word);
        }
    };

    // The longest context goes first
    add(triples, context.first + " " + context.second + " ");
    add(pairs, context.second + " ");
    add(words, "");
    return predictions;
}

void Predictor::Context::next() {
    if (word.empty())
        return;
    first = second;
    second = word;
    word.clear();
}

void Predictor::Context::clear() {
    first.clear();
    second.clear();
    word.clear();
}

bool Predictor::is_letter(const char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Predictor::ends_sentence(const char c) {
    return c == '.' || c == '!' || c == '?' || c == '\n';
}

void Predictor::insert(const Context &context) {
    if (context.word.empty())
        return;
    words.insert(context.word);
    pairs.insert(context.second + " " + context.word);
    triples.insert(context.first + " " + context.second + " " + context.word);
}
