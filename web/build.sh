#!/bin/sh
set -e
cd "$(dirname "$0")"
# One entry per line, without the ones the trie cannot store
cat ../data/searches.txt ../data/sentences.txt ../data/movies.txt ../data/words.txt | LC_ALL=C tr -d '\r' | LC_ALL=C grep -v '[^A-Za-z .,?!]' > corpus.txt
clang++ --target=wasm32 -std=c++20 -O2 -Wall -Wextra \
    -ffreestanding -fno-exceptions -fno-rtti -nostdlib -mbulk-memory \
    -Iwasm/shim -I../include \
    -Wl,--no-entry -Wl,--strip-all -Wl,-z,stack-size=1048576 \
    wasm/trie.cpp ../src/Trie.cpp ../src/Predictor.cpp -o trie.wasm
