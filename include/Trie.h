//
// Created by Bryannsss.
//

#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include "Node.h"

class Trie {
public:
    Trie();

    Trie(const Trie &) = delete;

    Trie &operator=(const Trie &) = delete;

    ~Trie();

    void insert(const std::string &word);

    bool search(const std::string &word) const;

    bool search_with(const std::string &prefix) const;

    // All the words with the prefix, in alphabetical order
    std::vector<std::string> suggest(const std::string &prefix) const;

    // The most frequent words with the prefix, the shortest first on a tie
    std::vector<std::string> suggest(const std::string &prefix, int limit) const;

private:
    struct Match {
        std::string word;
        int count;
    };

    Node *root;

    static int to_index(char c);

    static char to_char(int index);

    static bool is_alpha(const std::string &word);

    const Node *find(const std::string &word) const;

    std::vector<Match> matches(const std::string &prefix) const;

    static void DFS(std::string &word, const Node *node, std::vector<Match> &words);

    static void destroy(const Node *node);
};

#endif //TRIE_H
