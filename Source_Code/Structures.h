#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <vector>

struct Batch {
    int id;
    std::string name;
    int quantity;
    std::string expiry;
    std::string status = "Unscheduled";
};

class Stack {
    struct Node {
        Batch batch;
        Node* next;
    };
    Node* head = nullptr;
    int count = 0;

public:
    Stack() = default;
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    ~Stack();

    void push(const Batch& batch);
    bool pop();
    const Batch* top() const;
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
};

class Queue {
    struct Node {
        int id;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    Queue() = default;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    ~Queue();

    void enqueue(int id);
    bool dequeue();
    const int* front() const;
    bool cancel(int id);
    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
};

class BatchList {
    struct Node {
        Batch batch;
        Node* next;
    };
    Node* head = nullptr;
    int count = 0;

public:
    BatchList() = default;
    BatchList(const BatchList&) = delete;
    BatchList& operator=(const BatchList&) = delete;
    ~BatchList();

    Batch& insert(const Batch& batch);
    bool erase(int id);
    const Batch* search(int id) const;
    std::vector<const Batch*> records() const;
    int size() const { return count; }
};

class BatchIndex {
    struct Node {
        Batch* batch;
        Node* left = nullptr;
        Node* right = nullptr;
    };
    Node* root = nullptr;

    static void clear(Node* node);
    static Node* remove(Node* node, int id);
    static void collect(const Node* node, bool preorder, std::vector<const Batch*>& result);

public:
    BatchIndex() = default;
    BatchIndex(const BatchIndex&) = delete;
    BatchIndex& operator=(const BatchIndex&) = delete;
    ~BatchIndex();

    bool insert(Batch& batch);
    void erase(int id);
    Batch* search(int id) const;
    std::vector<const Batch*> records(bool preorder) const;
};

#endif
