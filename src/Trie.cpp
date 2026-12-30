//
// Created by Bryannsss.
//

#include <algorithm>
#include "Trie.h"

Trie::Trie() : root(new Node()) {
}

Trie::~Trie() {
    destroy(root);
}

void Trie::insert(const std::string &word) {
    if (word.empty() || !is_alpha(word))
        return;

    Node *node = root;
    for (const char c: word) {
        Node *&child = node->children[to_index(c)];
        if (child == nullptr)
            child = new Node();
        node = child;
    }
    ++node->count;
}

bool Trie::search(const std::string &word) const {
    const Node *node = find(word);
    return node != nullptr && node->count > 0;
}

bool Trie::search_with(const std::string &prefix) const {
    return find(prefix) != nullptr;
}

std::vector<std::string> Trie::suggest(const std::string &prefix) const {
    std::vector<std::string> suggestions;
    for (const Match &match: matches(prefix))
        suggestions.push_back(match.word);
    return suggestions;
}

std::vector<std::string> Trie::suggest(const std::string &prefix, const int limit) const {
    std::vector<Match> words = matches(prefix);
    const int size = std::max(0, std::min(limit, static_cast<int>(words.size())));
    std::partial_sort(words.begin(), words.begin() + size, words.end(), [](const Match &a, const Match &b) {
        if (a.count != b.count)
            return a.count > b.count;
        if (a.word.size() != b.word.size())
            return a.word.size() < b.word.size();
        return a.word < b.word;
    });

    std::vector<std::string> suggestions;
    for (int i = 0; i < size; ++i)
        suggestions.push_back(words[i].word);
    return suggestions;
}

int Trie::to_index(const char c) {
    if (c == ' ') return 26;
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= 'A' && c <= 'Z') return c - 'A';
    return -1;
}

char Trie::to_char(const int index) {
    return index == 26 ? ' ' : static_cast<char>('a' + index);
}

bool Trie::is_alpha(const std::string &word) {
    return std::all_of(word.begin(), word.end(), [](const char c) {
        return to_index(c) != -1;
    });
}

const Node *Trie::find(const std::string &word) const {
    const Node *node = root;
    for (const char c: word) {
        const int index = to_index(c);
        if (index == -1 || node->children[index] == nullptr)
            return nullptr;
        node = node->children[index];
    }
    return node;
}

std::vector<Trie::Match> Trie::matches(const std::string &prefix) const {
    std::vector<Match> words;
    const Node *node = find(prefix);
    if (node == nullptr)
        return words;

    std::string word;
    for (const char c: prefix)
        word.push_back(to_char(to_index(c)));
    DFS(word, node, words);
    return words;
}

void Trie::DFS(std::string &word, const Node *node, std::vector<Match> &words) {
    if (node->count > 0)
        words.push_back({word, node->count});

    for (int i = 0; i < Node::SIZE; ++i)
        if (node->children[i] != nullptr) {
            word.push_back(to_char(i));
            DFS(word, node->children[i], words);
            word.pop_back();
        }
}

void Trie::destroy(const Node *node) {
    if (node == nullptr)
        return;

    for (const Node *child: node->children)
        destroy(child);
    delete node;
}
