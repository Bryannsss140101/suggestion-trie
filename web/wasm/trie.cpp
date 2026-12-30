#include "Predictor.h"

#define EXPORT(name) extern "C" __attribute__((export_name(#name)))

// Allocator with one free list per power of two
using size_type = decltype(sizeof 0);
extern "C" unsigned char __heap_base;

static constexpr size_type HEADER = 16;
static void *freeLists[32];
static size_type heap = 0;

void *operator new(size_type size) {
    int level = 4;
    while ((static_cast<size_type>(1) << level) < size + HEADER)
        ++level;

    void *block = freeLists[level];
    if (block != nullptr) {
        freeLists[level] = *reinterpret_cast<void **>(static_cast<char *>(block) + HEADER);
        return static_cast<char *>(block) + HEADER;
    }
    if (heap == 0)
        heap = (reinterpret_cast<size_type>(&__heap_base) + HEADER - 1) / HEADER * HEADER;
    const size_type address = heap;
    heap += static_cast<size_type>(1) << level;
    const size_type memory = __builtin_wasm_memory_size(0) * 65536;
    if (heap > memory && __builtin_wasm_memory_grow(0, (heap - memory) / 65536 + 16) == static_cast<size_type>(-1))
        __builtin_trap();
    *reinterpret_cast<int *>(address) = level;
    return reinterpret_cast<char *>(address) + HEADER;
}

void operator delete(void *pointer) noexcept {
    if (pointer == nullptr)
        return;
    char *block = static_cast<char *>(pointer) - HEADER;
    const int level = *reinterpret_cast<int *>(block);
    *static_cast<void **>(pointer) = freeLists[level];
    freeLists[level] = block;
}

void operator delete(void *pointer, size_type) noexcept { operator delete(pointer); }
void *operator new[](size_type size) { return operator new(size); }
void operator delete[](void *pointer) noexcept { operator delete(pointer); }
void operator delete[](void *pointer, size_type) noexcept { operator delete(pointer); }

static Predictor *predictor = nullptr;
static char *text = nullptr;

// Reserves the text shared with JavaScript
EXPORT(buffer) char *buffer(int size) {
    delete[] text;
    return text = new char[size];
}

EXPORT(learn) void learn(int size) {
    if (predictor == nullptr)
        predictor = new Predictor;
    predictor->learn(std::string(text, size));
}

// Writes the completions over the text, one per line, and returns their length
EXPORT(complete) int complete(int size, int limit, int capacity) {
    int length = 0;
    for (const std::string &word: predictor->complete(std::string(text, size), limit)) {
        if (length + static_cast<int>(word.size()) + 1 > capacity)
            break;
        for (const char c: word)
            text[length++] = c;
        text[length++] = '\n';
    }
    return length;
}
