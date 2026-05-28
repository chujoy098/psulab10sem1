struct Node
{
    int   key;
    Node* next;

    Node(int k, Node* n = nullptr) : key(k), next(n) {}
};
typedef Node* PNode;