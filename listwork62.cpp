#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <initializer_list>
#include "node.cpp"

class ForwardList
{
public:
    PNode P1;
    ForwardList() : P1(nullptr) {}
    ~ForwardList()
    {while (P1)
        {PNode tmp = P1;
        P1 = P1->next;
        delete tmp;
        }
    }
    void insertSorted(int key)
    {
        if (!P1 || key >= P1->key)
        {
            P1 = new Node(key, P1);
            return;
        }
        PNode cur = P1;
        while (cur->next && cur->next->key >= key) //find correct place
            cur = cur->next;
        cur->next = new Node(key, cur->next);
    }
    PNode back() const
    {
        if (!P1) return nullptr;
        PNode cur = P1;
        while (cur->next) cur = cur->next;
        return cur;
    }

    bool isEmpty() const { return P1 == nullptr; }

    void print(PNode mark = nullptr, const std::string& label = "") const
    {
        if (isEmpty()) { std::cout << "  (empty)\n"; return; }

        std::cout << "  P1=" << P1 << "\n  ";
        for (PNode cur = P1; cur; cur = cur->next)
        {
            std::cout << cur->key;
            if (cur == mark && !label.empty())
                std::cout << "(" << label << ")";
            std::cout << (cur->next ? " -> " : " -> null");
        }
        std::cout << "\n";
    }
};

class FileReader //I JUST REALIZED I FORGOT I ALREADY DID THIS ONE BEFORE OMG
{
public:
    explicit FileReader(const std::string& filename)
    {
        std::ifstream fin(filename);
        if (!fin)
        {
            std::cerr << ("Cannot open \"" + filename + "\".");
            return;}

        if (!(fin >> n_) || n_ <= 0)
            {std::cerr << ("Invalid N in first line.");
            return;}

        values_.resize(n_);
        for (int i = 0; i < n_; ++i)
            if (!(fin >> values_[i]))
            {
                std::cerr<<(
                    "Expected " + std::to_string(n_) +
                    " integers; could not read value #" + std::to_string(i + 1)); return;}
    }

    int n() const { return n_; }
    const std::vector<int>& values() const { return values_; }

private:
    int              n_ = 0;
    std::vector<int> values_;
};


void lw62()
{
    
    FileReader reader("input.txt");
    std::cout << "Read " << reader.n() << " values: ";
    for (int v : reader.values()) std::cout << v << " ";
    std::cout << "\n\n";

    ForwardList list;

    for (int v : reader.values())
    {
        list.insertSorted(v);
        std::cout << "insertSorted(" << v << "):\n";
        list.print();
        std::cout << "\n";
    }

    PNode Plast = list.back();
    std::cout << "\n";
    std::cout << "Final sorted list (descending):\n";
    list.print(Plast, "Plast");
    std::cout << "\n";
    std::cout << "Pointer to last element  Plast = " << Plast    << "\n"
              << "Plast->key                     = " << Plast->key << "\n";
    return;
}
