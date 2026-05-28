#include <iostream>
#include "node.cpp"

class Stack
{
public:
    Stack() : top_(nullptr), size_(0)
    { //im too lazy to randomly generate some elements
        push(10);
        push(20);
        push(30);
    }
    // kill stack = no kitten left behind
    ~Stack()
    {
        while (top_)
        {
            Node* tmp = top_;
            top_      = top_->next;
            delete tmp;
        }
    }

    Node* push(int key)
    {
        top_ = new Node(key, top_);
        ++size_;
        return top_;
    }

    int pop()
    {
        if (!top_) return -1;

        Node* tmp = top_;
        int   val = tmp->key;
        top_      = top_->next;
        delete tmp;
        --size_;
        return val;
    }
//let's have a looksie 👀👀👀👀👀👀👀👀
    const Node* peek() const { return top_; }

    int  size()    const { return size_; }
    bool isEmpty() const { return top_ == nullptr; }

    void print(const std::string& label = "") const
    {
        if (!label.empty())
            std::cout << label << "\n";

        std::cout << "  Size: " << size_ << "\n";

        if (isEmpty())
        {
            std::cout << "  (empty)\n";
            return;
        }

        int position = 0;
        for (const Node* cur = top_; cur; cur = cur->next, ++position)
        {
            std::cout << "  [" << position << "]"
                      << "  key=" << cur->key
                      << "  addr=" << cur
                      << "  next=" << cur->next
                      << (cur == top_     ? "  <- TOP"    : "")
                      << (!cur->next      ? "  <- BOTTOM" : "")
                      << "\n";
        }
        std::cout << "\n";
    }

private:
    Node* top_;
    int   size_;
};
void d3()
{
    std::cout << "dynamic3. Stack\n";
    Stack s;
    s.print("After construction (3 elements pushed automatically):");
    int inp;
    std::cout<<"inp number: \n";
    std::cin>>inp;
    Node* ptr = s.push(inp);
    std::cout << "push returned pointer: " << ptr
              << "  (key=" << ptr->key << ")\n\n";
    s.print("After push(50):");
    std::cout << "peek() -> key=" << s.peek()->key << "\n\n";
    std::cout << "Popping all elements:\n";
    while (!s.isEmpty())
        std::cout << "  popped -> " << s.pop() << "\n";
    std::cout << "\n";
    s.print("After all pops:");
    return;
}