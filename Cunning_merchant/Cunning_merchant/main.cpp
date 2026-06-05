#include <iostream>
#include <limits>
#include "logic.h"

int main() {
    int N = 0; // number of tukes
    int M = 0; // day of the month (first discard)
    int K = 0; // interval of skipped tukes
    while (true) {
        std::cout << "Enter the number of tukes per merchant (N): ";
        while (!(std::cin >> N) || N <= 0) {
            std::cout << "Enter the number > 0:";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Enter the day of the month for the first discard: ";
        while (!(std::cin >> M) || M < 1 || M > 31) {
            std::cout << "Enter the number 1 - 31:";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (M < 1 || M > 31) {
            std::cout << "Invalid starting day M. Must be between 1 and 31" << std::endl;
            return 1;
        }

        std::cout << "Enter the interval of skipped tukes (K): ";
        while (!(std::cin >> K) || K < 0) {
            std::cout << "Enter the number >= 0:";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        CircularList shipDeck(N);

        shipDeck.simulateElimination(N, M, K);
        shipDeck.printResults(N);
    }
    return 0;
}
