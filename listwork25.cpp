#include <iostream>
#include <string>
#include <initializer_list>
#include "node.cpp"

class ForwardList {
public:
    PNode P1;
    ForwardList() : P1(nullptr) {}
    ForwardList(std::initializer_list<int> values) : P1(nullptr) { for (int v : values) pushBack(v); }
    ~ForwardList() { while(P1){ PNode t=P1; P1=P1->next; delete t; } }

    void pushBack(int key) {
        PNode node = new Node(key);
        if (!P1) { P1 = node; return; }
        PNode cur = P1; while (cur->next) cur = cur->next; cur->next = node;
    }

    PNode back() const {
        if (!P1) return nullptr;
        PNode cur = P1; while (cur->next) cur = cur->next; return cur;
    }
    PNode insertMBeforeEverySecond(int M) {
        if (!P1 || !P1->next) return back(); // 0 or 1 elements: there is nothing we can do

        PNode prev = P1;
        PNode cur  = P1->next;
        int   pos  = 2;

        while (cur) {
            if (pos % 2 == 0) {
                PNode inserted = new Node(M, cur);
                prev->next = inserted;
                prev = cur;
                cur = cur->next;
            } else {
                prev = cur;
                cur = cur->next;
            }
            ++pos;
        }
        return back();
    }

    PNode findSecondDivisibleBy6() const {
        int count = 0;
        for (PNode cur = P1; cur; cur = cur->next)
            if (cur->key % 6 == 0 && ++count == 2) return cur;
        throw std::runtime_error(
            count == 0 ? "No element divisible by 6 found."
                       : "Only one element divisible by 6 found.");
    }

    void print(PNode mark=nullptr, const std::string& label="") const {
        std::cout << "  P1=" << P1 << "\n  ";
        for (PNode cur=P1; cur; cur=cur->next) {
            std::cout << cur->key;
            if (cur == mark && !label.empty()) std::cout << "(" << label << ")";
            std::cout << (cur->next ? " -> " : " -> null");
        }
        std::cout << "\n";
    }
};

int lw25() {
    std::cout << "lw25. M before every second elt\n";

    int M;
    std::cout << "Enter M: ";
    std::cin >> M;
    std::cout << "\n";
    { //even number list (6)
        ForwardList list = {4, 12, 9, 7, 18, 33};
        std::cout << "── Even-length list (6 elements), M=" << M << " ──\n";
        std::cout << "Before:\n"; list.print(); std::cout << "\n";

        PNode Plast = list.insertMBeforeEverySecond(M);

        std::cout << "After:\n"; list.print(Plast, "Plast"); std::cout << "\n";
        std::cout << "Pointer to last element  Plast = " << Plast << "\n"
                  << "Plast->key               = "      << Plast->key << "\n\n";
    }

    // odd number list (5)
    {
        ForwardList list = {4, 12, 9, 7, 18};
        std::cout << "── Odd-length list (5 elements), M=" << M << " ──\n";
        std::cout << "Before:\n"; list.print(); std::cout << "\n";

        PNode Plast = list.insertMBeforeEverySecond(M);

        std::cout << "After:\n"; list.print(Plast, "Plast"); std::cout << "\n";
        std::cout << "Pointer to last element  Plast = " << Plast << "\n"
                  << "Plast->key               = "      << Plast->key << "\n\n";
    }
}
