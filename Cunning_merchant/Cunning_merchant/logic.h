#ifndef LOGIC_H
#define LOGIC_H

class CircularList {
private:
    struct Node {
        int originalPosition; 
        int owner;            
        Node* next;
    };

    Node* head; 
    int totalTukes; 

    void createCircularList(int count);

public:
    CircularList(int N);

    ~CircularList();

    void simulateElimination(int N, int M, int K);

    void printResults(int N);
};

#endif 
