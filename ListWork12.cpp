#include <iostream>
#include <string>
#include <initializer_list>
#include "node.cpp"

class ForwardList {
public:
    PNode P1;
    ForwardList() : P1(nullptr) {}
    ForwardList(std::initializer_list<int> values) : P1(nullptr) { for(int v:values) pushBack(v); }
    ~ForwardList() { while(P1){ PNode t=P1; P1=P1->next; delete t; } }
 
    void pushBack(int key) {
        PNode node=new Node(key);
        if(!P1){P1=node;return;}
        PNode cur=P1; while(cur->next) cur=cur->next; cur->next=node;
    }
 
    PNode findSecondDivisibleBy6() const {
        int count = 0;
        for (PNode cur = P1; cur; cur = cur->next) {
            if (cur->key % 6 == 0) {
                ++count;
                if (count == 2)
                    return cur;   // Px
            }
        }
        std::cerr << "no two div by 6 found in list.\n";
    }
 
    void print(PNode m1=nullptr, const std::string& l1="",
               PNode m2=nullptr, const std::string& l2="") const {
        std::cout << "  P1=" << P1 << "\n  ";
        for (PNode cur=P1; cur; cur=cur->next) {
            std::cout << cur->key;
            if (cur==m1 && !l1.empty()) std::cout << "(" << l1 << ")";
            if (cur==m2 && !l2.empty()) std::cout << "(" << l2 << ")";
            std::cout << (cur->next ? " -> " : " -> null");
        }
        std::cout << "\n";
    }
};
 
void lw12() {
    std::cout << "lw12. forwardlist.\n";
    ForwardList list = {4, 12, 9, 7, 18, 33}; // should op Px to 18
    std::cout << "List contents:\n";
    list.print();
    std::cout << "\n";
 
    
        PNode Px = list.findSecondDivisibleBy6();
 
        // Find the first divisible-by-6 node just for annotation
        PNode first = list.P1;
        while (first && first->key % 6 != 0) first = first->next;
 
        std::cout << "1st element divisible by 6 : " << first->key << "\n"
                  << "2nd element divisible by 6 : " << Px->key    << "  ← Px\n\n";
 
        std::cout << "Annotated list:\n";
        list.print(first, "1st%6==0", Px, "Px");
        std::cout << "\n";
 
        std::cout << "Px address : " << Px       << "\n"
                  << "Px->key    : " << Px->key  << "\n"
                  << "Px->next   : " << Px->next << "\n";
        return;
}
