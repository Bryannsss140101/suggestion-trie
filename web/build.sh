#!/bin/sh
set -e
cd "$(dirname "$0")"
cat ../data/sentences.txt ../data/paragraphs.txt > corpus.txt
clang++ --target=wasm32 -std=c++20 -O2 -Wall -Wextra \
    -ffreestanding -fno-exceptions -fno-rtti -nostdlib -mbulk-memory \
    -Iwasm/shim -I../include \
    -Wl,--no-entry -Wl,--strip-all -Wl,-z,stack-size=1048576 \
    wasm/trie.cpp ../src/Trie.cpp ../src/Predictor.cpp -o trie.wasm
