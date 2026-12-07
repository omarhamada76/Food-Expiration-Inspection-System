#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <cstddef>
#include <memory>
#include <string>
#include <utility>

struct Batch {
    int id;
    std::string name;
    int quantity;
    std::string expiry;
    std::string status = "Unscheduled";
};

template <typename T>
struct ChainNode {
    T value;
    std::unique_ptr<ChainNode> next;
    explicit ChainNode(T item) : value(std::move(item)) {}
};

class Stack {
    std::unique_ptr<ChainNode<Batch>> head;
    std::size_t count = 0;

public:
    void push(const Batch& item);
    bool pop();
    const Batch* top() const;
    bool isEmpty() const { return count == 0; }
    std::size_t size() const { return count; }
};

class Queue {
    std::unique_ptr<ChainNode<int>> head;
    ChainNode<int>* tail = nullptr;
    std::size_t count = 0;

public:
    void enqueue(int id);
    bool dequeue();
    const int* front() const;
    bool cancel(int id);
    bool isEmpty() const { return count == 0; }
    std::size_t size() const { return count; }
};

class BatchList {
    std::unique_ptr<ChainNode<Batch>> head;
    std::size_t count = 0;

public:
    Batch& insert(Batch item);
    bool erase(int id);
    const Batch* search(int id) const;
    std::size_t size() const { return count; }

    template <typename Visit>
    void traverse(Visit visit) const {
        for (const auto* node = head.get(); node; node = node->next.get()) {
            visit(node->value);
        }
    }
};

class BatchIndex {
    struct Node {
        Batch* batch;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        explicit Node(Batch& value) : batch(&value) {}
    };
    std::unique_ptr<Node> root;

    template <typename Visit>
    static void traverse(const Node* node, bool preorder, const Visit& visit) {
        if (!node) return;
        if (preorder) visit(*node->batch);
        traverse(node->left.get(), preorder, visit);
        if (!preorder) visit(*node->batch);
        traverse(node->right.get(), preorder, visit);
    }

public:
    bool insert(Batch& batch);
    bool erase(int id);
    Batch* search(int id) const;

    template <typename Visit>
    void inorder(Visit visit) const { traverse(root.get(), false, visit); }

    template <typename Visit>
    void preorder(Visit visit) const { traverse(root.get(), true, visit); }
};

#endif
