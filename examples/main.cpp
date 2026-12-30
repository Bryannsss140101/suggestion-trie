#include <exception>
#include <iostream>
#include "Suggestion.h"

int main(int argc, char *argv[]) {
    try {
        const Suggestion suggestion(argc > 1 ? argv[1] : "data/movies.txt");
        suggestion.search();
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return 0;
}
