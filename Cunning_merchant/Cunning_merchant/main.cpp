#include <iostream>
#include <limits>
#include <fstream>
#include <random>
#include "logic.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    int N = 0; // number of tukes
    int M = 0; // day of the month (first discard)
    int K = 0; // interval of skipped tukes

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disN(1, 100);  
    std::uniform_int_distribution<> disM(1, 31);  
    std::uniform_int_distribution<> disK(0, 50);   

    while (true) {
        std::cout << "\nSelect input method:\n";
        std::cout << "1. Manual input\n";
        std::cout << "2. Read from file (input.txt)\n";
        std::cout << "3. Random generation\n";
        std::cout << "4. Exit\n";
        std::cout << "Your choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            clearInput();
            continue;
        }

        if (choice == 4) break;

        bool validData = false;

        if (choice == 1) {
            std::cout << "Enter the number of tukes per merchant (N): ";
            while (!(std::cin >> N) || N <= 0) {
                std::cout << "Enter the number > 0: ";
                clearInput();
            }

            std::cout << "Enter the day of the month for the first discard (M): ";
            while (!(std::cin >> M) || M < 1 || M > 31) {
                std::cout << "Enter the number 1 - 31: ";
                clearInput();
            }

            std::cout << "Enter the interval of skipped tukes (K): ";
            while (!(std::cin >> K) || K < 0) {
                std::cout << "Enter the number >= 0: ";
                clearInput();
            }
            validData = true;

        }
        else if (choice == 2) {
            std::ifstream file("input.txt");
            if (!file.is_open()) {
                std::cout << "Error: Could not open 'input.txt'!" << std::endl;
                continue;
            }

            if (file >> N >> M >> K) {
                if (N > 0 && M >= 1 && M <= 31 && K >= 0) {
                    std::cout << "Successfully read from file: N=" << N << ", M=" << M << ", K=" << K << std::endl;
                    validData = true;
                }
                else {
                    std::cout << "Error: Invalid data values inside the file." << std::endl;
                }
            }
            else {
                std::cout << "Error: Failed to read 3 numbers from file." << std::endl;
            }
            file.close();

        }
        else if (choice == 3) {
            N = disN(gen);
            M = disM(gen);
            K = disK(gen);
            std::cout << "Generated values: N=" << N << ", M=" << M << ", K=" << K << std::endl;
            validData = true;
        }
        else {
            std::cout << "Invalid choice. Try again." << std::endl;
            continue;
        }

        if (validData) {
            CircularList shipDeck(N);
            shipDeck.simulateElimination(N, M, K);
            shipDeck.printResults(N);
        }
    }
    return 0;
}
