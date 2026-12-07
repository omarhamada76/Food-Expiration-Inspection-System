#include "Structures.h"

void Stack::push(const Batch& item) {
    auto node = std::make_unique<ChainNode<Batch>>(item);
    node->next = std::move(head);
    head = std::move(node);
    ++count;
}

bool Stack::pop() {
    if (isEmpty()) return false;
    auto removed = std::move(head);
    head = std::move(removed->next);
    --count;
    return true;
}

const Batch* Stack::top() const {
    return head ? &head->value : nullptr;
}

void Queue::enqueue(int id) {
    auto node = std::make_unique<ChainNode<int>>(id);
    auto* newTail = node.get();
    if (tail) tail->next = std::move(node);
    else head = std::move(node);
    tail = newTail;
    ++count;
}

bool Queue::dequeue() {
    if (isEmpty()) return false;
    auto removed = std::move(head);
    head = std::move(removed->next);
    if (!head) tail = nullptr;
    --count;
    return true;
}

const int* Queue::front() const {
    return head ? &head->value : nullptr;
}

bool Queue::cancel(int id) {
    auto* link = &head;
    ChainNode<int>* previous = nullptr;
    while (*link && (*link)->value != id) {
        previous = link->get();
        link = &(*link)->next;
    }
    if (!*link) return false;
    auto removed = std::move(*link);
    if (removed.get() == tail) tail = previous;
    *link = std::move(removed->next);
    --count;
    return true;
}

Batch& BatchList::insert(Batch item) {
    auto node = std::make_unique<ChainNode<Batch>>(std::move(item));
    node->next = std::move(head);
    head = std::move(node);
    ++count;
    return head->value;
}

bool BatchList::erase(int id) {
    auto* link = &head;
    while (*link && (*link)->value.id != id) link = &(*link)->next;
    if (!*link) return false;
    auto removed = std::move(*link);
    *link = std::move(removed->next);
    --count;
    return true;
}

const Batch* BatchList::search(int id) const {
    for (const auto* node = head.get(); node; node = node->next.get()) {
        if (node->value.id == id) return &node->value;
    }
    return nullptr;
}

bool BatchIndex::insert(Batch& batch) {
    auto* link = &root;
    while (*link) {
        int key = (*link)->batch->id;
        if (batch.id == key) return false;
        link = batch.id < key ? &(*link)->left : &(*link)->right;
    }
    *link = std::make_unique<Node>(batch);
    return true;
}

Batch* BatchIndex::search(int id) const {
    auto* node = root.get();
    while (node) {
        int key = node->batch->id;
        if (id == key) return node->batch;
        node = id < key ? node->left.get() : node->right.get();
    }
    return nullptr;
}

bool BatchIndex::erase(int id) {
    auto* link = &root;
    while (*link && (*link)->batch->id != id) {
        link = id < (*link)->batch->id ? &(*link)->left : &(*link)->right;
    }
    if (!*link) return false;

    if ((*link)->left && (*link)->right) {
        // Replace the reference with the next key, then unlink its old node.
        auto* successor = &(*link)->right;
        while ((*successor)->left) successor = &(*successor)->left;
        (*link)->batch = (*successor)->batch;
        link = successor;
    }

    auto removed = std::move(*link);
    *link = removed->left ? std::move(removed->left) : std::move(removed->right);
    return true;
}
