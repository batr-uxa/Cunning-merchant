#include "logic.h"
#include <iostream>

// Constructor
CircularList::CircularList(int N) {
    totalTukes = 2 * N;
    head = nullptr;
    createCircularList(totalTukes);
}

// Destructor
CircularList::~CircularList() {
    if (head == nullptr) return;

    Node* current = head;
    Node* nextNode = nullptr;
    do {
        nextNode = current->next;
        delete current;
        current = nextNode;
    } while (current != head);

    head = nullptr;
}

// Create ring
void CircularList::createCircularList(int count) {
    if (count <= 0) return;

    head = new Node{ 1, 0, nullptr };
    Node* current = head;

    for (int i = 2; i <= count; ++i) {
        current->next = new Node{ i, 0, nullptr };
        current = current->next;
    }
    current->next = head; 
}

// elemination cargo
void CircularList::simulateElimination(int N, int M, int K) {
    if (head == nullptr) return;

    int Pos1 = ((M - 1) % totalTukes) + 1;
    Node* current = head;
    Node* prev = nullptr;

    while (current->originalPosition != Pos1) {
        prev = current;
        current = current->next;
    }

    if (prev == nullptr) {
        prev = head;
        while (prev->next != head) {
            prev = prev->next;
        }
    }

    for (int discardedCount = 0; discardedCount < N; ++discardedCount) {
        current->owner = 2; 
        prev->next = current->next;

        Node* toDelete = current;
        current = prev->next;

        if (toDelete == head) {
            head = current;
        }

        delete toDelete;

        if (discardedCount == N - 1) {
            break;
        }

        for (int i = 0; i < K; ++i) {
            prev = current;
            current = current->next;
        }
    }

    Node* survivor = head;
    if (survivor != nullptr) {
        do {
            survivor->owner = 1;
            survivor = survivor->next;
        } while (survivor != head);
    }
}

void CircularList::printResults(int N) {
    if (head == nullptr) return;

    bool* isSafe = new bool[2 * N + 1];
    for (int i = 1; i <= 2 * N; ++i) {
        isSafe[i] = false;
    }

    Node* current = head;
    do {
        if (current->owner == 1) {
            isSafe[current->originalPosition] = true;
        }
        current = current->next;
    } while (current != head);

    std::cout << "The cunning merchant should place his tukes at positions:\n";
    for (int i = 1; i <= 2 * N; ++i) {
        if (isSafe[i]) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;

    std::cout << "\nDeck arrangement visualization (1 - Cunning Merchant, 2 - Discarded):\n";
    for (int i = 1; i <= 2 * N; ++i) {
        std::cout << "Position " << i << ": " << (isSafe[i] ? "Merchant 1 (Safe)" : "Merchant 2 (Discarded)") << "\n";
    }
    std::cout << std::endl;

    delete[] isSafe;
}
