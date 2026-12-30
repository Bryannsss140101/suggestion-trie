//
// Created by Bryan on 12/15/2024.
//

#ifndef NODE_H
#define NODE_H

struct Node {
    // Letters a-z and space
    static constexpr int SIZE = 27;

    Node *children[SIZE] = {};
    int count = 0; // Times the word was inserted, 0 if no word ends here
};

#endif //NODE_H
