#include <iostream>
#include <string>
#include "node.cpp"
class Queue
{
public:
    PNode front;
    PNode back;

    Queue() : front(nullptr), back(nullptr) {}
    ~Queue()
    {
        while (front)
        {
            PNode tmp = front;
            front     = front->next;
            delete tmp;
        }
        back = nullptr;
    }
    void enqueue(int key)
    {
        PNode node = new Node(key);
        if (!back)
            front = back = node;
        else
        {
            back->next = node;
            back       = node;
        }
    }

    bool isEmpty() const { return front == nullptr; }

    void print(const std::string& label = "") const
    {
        if (!label.empty()) std::cout << label << "\n";
        if (isEmpty()) { std::cout << "  (empty)\n\n"; return; }

        std::cout << "  front=" << front << "  back=" << back << "\n  ";
        for (PNode cur = front; cur; cur = cur->next)
            std::cout << cur->key << (cur->next ? " -> " : " -> null");
        std::cout << "\n\n";
    }
};


void merge(Queue& Q1, Queue& Q2)
{
    if (Q2.isEmpty()) return;

    if (Q1.isEmpty())
    {
        Q1.front = Q2.front;
        Q1.back  = Q2.back;
    }
    else
    {
        Q1.back->next = Q2.front;   // P3->next = P2
        Q1.back       = Q2.back;    // P3 now becomes P4
    }

    Q2.front = Q2.back = nullptr;
}

void d25()
{
    std::cout << "dynamic25. queue merger.\n";
    Queue Q1, Q2;
    for (int v : {10, 20, 30}) Q1.enqueue(v);// i am STILL too lazy to randomly generate a queue
    for (int v : {40, 50, 60}) Q2.enqueue(v);

    PNode& P1 = Q1.front;
    PNode& P3 = Q1.back;
    PNode& P2 = Q2.front;
    PNode& P4 = Q2.back;

    std::cout << "Before merge:\n";
    std::cout << "  P1 (Q1 front) = " << P1
              << "  P3 (Q1 back) = " << P3 << "\n";
    std::cout << "  P2 (Q2 front) = " << P2
              << "  P4 (Q2 back) = " << P4 << "\n\n";
    Q1.print("Queue 1 (P1 → P3):");
    Q2.print("Queue 2 (P2 → P4):");

    merge(Q1, Q2);

    std::cout << "After merge:\n";
    std::cout << "  Beginning of merged queue  P1 = " << P1 << "\n";
    std::cout << "  End of merged queue  P4 = " << P4 << "\n\n";
    Q1.print("Merged queue (P1 → P4):");

    return;
}