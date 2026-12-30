//
// Created by Bryannsss.
//

#include <algorithm>
#include "Predictor.h"

void Predictor::learn(const std::string &text) {
    Context context;
    std::string sentence;
    const auto end_word = [&] {
        if (context.word.empty())
            return;
        insert(context);
        sentence = sentence.empty() ? context.word : sentence + " " + context.word;
        context.next();
    };
    const auto end_sentence = [&] {
        sentences.insert(sentence);
        sentence.clear();
        context.clear();
    };

    for (const char c: text) {
        if (is_letter(c)) {
            context.word.push_back(c);
            continue;
        }
        end_word();
        if (ends_sentence(c))
            end_sentence();
    }
    end_word();
    end_sentence();
}

Predictor::Context Predictor::read(const std::string &text) {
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
    return context;
}

std::vector<std::string> Predictor::predict(const std::string &text, const int limit) const {
    const Context context = read(text);
    std::vector<std::string> predictions = predict(context, limit);
    add(words, "", context.word, limit, predictions);
    return predictions;
}

std::vector<std::string> Predictor::predict(const Context &context, const int limit) const {
    std::vector<std::string> predictions;
    // The longest context goes first
    add(triples, context.first + " " + context.second + " ", context.word, limit, predictions);
    add(pairs, context.second + " ", context.word, limit, predictions);
    return predictions;
}

void Predictor::add(const Trie &trie, const std::string &before, const std::string &typed, const int limit,
                    std::vector<std::string> &predictions) {
    // Extra results cover the ones that are repeated or already typed
    for (const std::string &phrase: trie.suggest(before + typed, 2 * limit + 1)) {
        const std::string word = phrase.substr(before.size());
        if (static_cast<int>(predictions.size()) < limit && word.size() > typed.size()
            && std::find(predictions.begin(), predictions.end(), word) == predictions.end())
            predictions.push_back(word);
    }
}

std::vector<std::string> Predictor::complete(const std::string &text, const int limit) const {
    std::vector<std::string> completions;
    if (limit <= 0)
        return completions;

    // One more, because the text itself is skipped
    for (const std::string &sentence: sentences.suggest(text, limit + 1))
        if (sentence.size() > text.size() && static_cast<int>(completions.size()) < limit)
            completions.push_back(sentence);
    const Context context = read(text);
    if (completions.size() > 0 || context.second.empty())
        return completions;

    std::string before = text;
    while (!before.empty() && is_letter(before.back()))
        before.pop_back();
    for (const std::string &word: predict(context, limit))
        completions.push_back(before + word);
    return completions;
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
    words.insert(context.word);
    pairs.insert(context.second + " " + context.word);
    triples.insert(context.first + " " + context.second + " " + context.word);
}
