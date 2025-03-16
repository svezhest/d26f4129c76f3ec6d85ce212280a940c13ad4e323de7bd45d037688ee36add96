#pragma once
#include <cstddef>

struct Node {
    int value;
    Node *next;
};

void revert(Node **head);

void cleanup(Node *head);
