#include <algorithm>
#include <iostream>
#include <map>
#include <random>
#include <tuple>
#include "Predictor.h"

using Words = std::vector<std::string>;

static int failures = 0;

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "line " << __LINE__ << ": " #condition "\n"; \
            ++failures; \
        } \
    } while (false)

void testSearch() {
    Trie trie;
    CHECK(!trie.search("a"));
    CHECK(trie.suggest("a").empty());

    for (const char *word: {"Matrix", "Matilda", "Moana", "Notting Hill"})
        trie.insert(word);
    CHECK(trie.search("matrix"));
    CHECK(trie.search("MATRIX"));
    CHECK(!trie.search("mat"));
    CHECK(!trie.search(""));
    CHECK(trie.search_with("mat"));
    CHECK(!trie.search_with("mu"));
    CHECK((trie.suggest("Mat") == Words{"matilda", "matrix"}));
    CHECK((trie.suggest("notting ") == Words{"notting hill"}));
    CHECK(trie.suggest("").size() == 4);
}

void testInvalidCharacters() {
    Trie trie;
    trie.insert("Am\xC3\xA9lie");
    trie.insert("r2d2");
    trie.insert("");
    CHECK(trie.suggest("").empty());
    trie.insert("alien");
    for (const char *prefix: {"1", "a1", "\xC3\xA9", "{", "a\n"}) {
        CHECK(!trie.search(prefix));
        CHECK(!trie.search_with(prefix));
        CHECK(trie.suggest(prefix).empty());
        CHECK(trie.suggest(prefix, 3).empty());
    }
}

void testFrequency() {
    Trie trie;
    for (const char *word: {"tea", "ten", "ten", "to", "to", "to", "tan"})
        trie.insert(word);
    CHECK((trie.suggest("t", 3) == Words{"to", "ten", "tan"}));
    CHECK((trie.suggest("te", 9) == Words{"ten", "tea"}));
    CHECK(trie.suggest("t", 0).empty());
    CHECK(trie.suggest("t", -1).empty());
}

void testAgainstMap() {
    std::mt19937 random(42);
    Trie trie;
    std::map<std::string, int> expected;
    const auto word = [&](const int max) {
        std::string text;
        for (int i = static_cast<int>(random() % max); i >= 0; --i)
            text.push_back("abc "[random() % 4]);
        return text;
    };

    for (int i = 0; i < 5000; ++i) {
        const std::string inserted = word(6), prefix = word(4);
        trie.insert(inserted);
        ++expected[inserted];
        CHECK(trie.search(prefix) == (expected.count(prefix) > 0));

        if (i % 20 != 0)
            continue;
        std::vector<std::tuple<int, std::size_t, std::string>> ranking;
        Words all;
        for (const auto &[text, count]: expected)
            if (text.compare(0, prefix.size(), prefix) == 0) {
                all.push_back(text);
                ranking.emplace_back(-count, text.size(), text);
            }
        std::sort(ranking.begin(), ranking.end());
        Words best;
        for (std::size_t n = 0; n < ranking.size() && n < 5; ++n)
            best.push_back(std::get<2>(ranking[n]));

        Words found = trie.suggest(prefix);
        std::sort(found.begin(), found.end());
        CHECK(found == all);
        CHECK(trie.suggest(prefix, 5) == best);
    }
}

void testPredictor() {
    Predictor predictor;
    CHECK(predictor.predict("a").empty());

    predictor.learn("Thank you for the help. Thank you for the coffee.\nThank you so much. See you soon!");
    CHECK((predictor.predict("") == Words{"thank", "see", "you"}));
    CHECK((predictor.predict("th") == Words{"thank", "the"}));
    CHECK((predictor.predict("Thank you ") == Words{"for", "so", "soon"}));
    CHECK((predictor.predict("see you ", 1) == Words{"soon"}));
    CHECK((predictor.predict("thank you s") == Words{"so", "soon", "see"}));
    CHECK((predictor.predict("thank you so") == Words{"soon"}));
    CHECK((predictor.predict("Hello. T", 1) == Words{"thank"}));
    CHECK((predictor.predict("for, the ", 2) == Words{"help", "coffee"}));
    CHECK(predictor.predict("xyz").empty());
    CHECK(predictor.predict("thank", 0).empty());
}

void testCompletion() {
    Predictor predictor;
    CHECK(predictor.complete("a").empty());

    predictor.learn("Binary search\nbinary search tree\r\nBinary, tree. Learn to code!\n\nlearn to draw");
    CHECK((predictor.complete("bin") == Words{"binary tree", "binary search", "binary search tree"}));
    CHECK((predictor.complete("Binary s", 1) == Words{"binary search"}));
    CHECK((predictor.complete("binary search") == Words{"binary search tree"}));
    CHECK((predictor.complete("learn to ") == Words{"learn to code", "learn to draw"}));
    CHECK((predictor.complete("I learn t", 1) == Words{"I learn to"}));
    CHECK(predictor.complete("xyz").empty());
    CHECK(predictor.complete("I like b").empty());
    CHECK(predictor.complete("\xC3\xA9").empty());
    CHECK(predictor.complete("bin", 0).empty());

    predictor.learn("binary search tree");
    CHECK((predictor.complete("bin", 1) == Words{"binary search tree"}));
}

int main() {
    testSearch();
    testInvalidCharacters();
    testFrequency();
    testAgainstMap();
    testPredictor();
    testCompletion();
    if (failures == 0)
        std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
