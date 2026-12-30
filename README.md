# Suggestion Trie

[![Build](https://github.com/Bryannsss140101/suggestion-trie/actions/workflows/ci.yml/badge.svg)](https://github.com/Bryannsss140101/suggestion-trie/actions/workflows/ci.yml)

A trie in C++20 for autocompletion and text prediction, with no dependencies beyond the standard library.

**[Live demo](https://bryannsss140101.github.io/suggestion-trie/)**

<p align="center">
  <a href="https://bryannsss140101.github.io/suggestion-trie/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="assets/images/trie-dark.svg">
      <img src="assets/images/trie-light.svg" alt="Trie with the words suggest, sugar and sun after typing su" width="480">
    </picture>
  </a>
</p>

The demo is a search box with suggestions. It runs the same C++ classes in the browser, compiled to WebAssembly.

## Usage

### Autocompletion

```cpp
#include "Trie.h"

Trie trie;
for (const char *word : {"sun", "sugar", "suggest", "sun"})
    trie.insert(word);

trie.search("sugar");     // true
trie.search_with("sug");  // true
trie.suggest("su");       // sugar, suggest, sun
trie.suggest("su", 1);    // sun, the most frequent
```

### Text prediction

```cpp
#include "Predictor.h"

Predictor predictor;
predictor.learn("How to draw. How to cook rice. Learn to cook.");

predictor.complete("how to ");     // how to draw, how to cook rice
predictor.complete("I learn t");   // I learn to
predictor.predict("how to ");      // cook, draw, to
```

`Predictor` stores sentences, words, pairs and triples of words in four tries. `complete` returns whole sentences, and `predict` returns only the next word.

## Functions

`L` is the length of the text and `M` is the number of nodes below the prefix.

| Function | Description | Time |
| :--- | :--- | :---: |
| `insert` | Adds a word, or counts it again | O(L) |
| `search` | Checks if a word exists | O(L) |
| `search_with` | Checks if a prefix exists | O(L) |
| `suggest` | Lists the words with a prefix | O(L + M) |

Words can contain the letters a to z and spaces. Uppercase letters are stored in lowercase, and words with other characters are ignored.

## Build and test

Requires CMake 3.16 and a C++20 compiler.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

The console example searches a file with one entry per line, such as `data/movies.txt`.

## License

Released under the [MIT License](LICENSE).
