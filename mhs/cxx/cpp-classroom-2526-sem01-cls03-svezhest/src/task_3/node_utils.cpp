#include "node_utils.hpp"

void revert(Node **head) {
    Node *current = *head;
    Node *previous = nullptr;
    Node *following = nullptr;

    while (current != nullptr) {
        following = current->next;
        current->next = previous;
        previous = current;
        current = following;
    }
    *head = previous;
}

void cleanup(Node *head) {
    while (head) {
        Node *temp = head->next;
        delete head;
        head = temp;
    }
}
