#include "Structures.h"

Stack::~Stack() {
    while (pop()) {}
}

void Stack::push(const Batch& batch) {
    head = new Node{batch, head};
    ++count;
}

bool Stack::pop() {
    if (isEmpty()) return false;
    Node* removed = head;
    head = head->next;
    delete removed;
    --count;
    return true;
}

const Batch* Stack::top() const {
    return head ? &head->batch : nullptr;
}

Queue::~Queue() {
    while (dequeue()) {}
}

void Queue::enqueue(int id) {
    Node* node = new Node{id, nullptr};
    if (isEmpty()) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    ++count;
}

bool Queue::dequeue() {
    if (isEmpty()) return false;
    Node* removed = head;
    head = head->next;
    if (isEmpty()) tail = nullptr;
    delete removed;
    --count;
    return true;
}

const int* Queue::front() const {
    return head ? &head->id : nullptr;
}

bool Queue::cancel(int id) {
    if (isEmpty()) return false;
    if (head->id == id) return dequeue();

    Node* previous = head;
    while (previous->next && previous->next->id != id) {
        previous = previous->next;
    }
    Node* removed = previous->next;
    if (!removed) return false;
    previous->next = removed->next;
    if (removed == tail) tail = previous;
    delete removed;
    --count;
    return true;
}

BatchList::~BatchList() {
    while (head) {
        Node* removed = head;
        head = head->next;
        delete removed;
    }
}

Batch& BatchList::insert(const Batch& batch) {
    head = new Node{batch, head};
    ++count;
    return head->batch;
}

bool BatchList::erase(int id) {
    Node* previous = nullptr;
    Node* current = head;
    while (current && current->batch.id != id) {
        previous = current;
        current = current->next;
    }
    if (!current) return false;
    if (previous) {
        previous->next = current->next;
    } else {
        head = current->next;
    }
    delete current;
    --count;
    return true;
}

const Batch* BatchList::search(int id) const {
    for (Node* node = head; node; node = node->next) {
        if (node->batch.id == id) return &node->batch;
    }
    return nullptr;
}

std::vector<const Batch*> BatchList::records() const {
    std::vector<const Batch*> result;
    result.reserve(count);
    for (Node* node = head; node; node = node->next) {
        result.push_back(&node->batch);
    }
    return result;
}

BatchIndex::~BatchIndex() {
    clear(root);
}

void BatchIndex::clear(Node* node) {
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

bool BatchIndex::insert(Batch& batch) {
    Node* parent = nullptr;
    Node* current = root;
    while (current) {
        if (batch.id == current->batch->id) return false;
        parent = current;
        current = batch.id < current->batch->id ? current->left : current->right;
    }
    Node* node = new Node{&batch};
    if (!parent) {
        root = node;
    } else if (batch.id < parent->batch->id) {
        parent->left = node;
    } else {
        parent->right = node;
    }
    return true;
}

Batch* BatchIndex::search(int id) const {
    Node* node = root;
    while (node) {
        if (id == node->batch->id) return node->batch;
        node = id < node->batch->id ? node->left : node->right;
    }
    return nullptr;
}

void BatchIndex::erase(int id) {
    root = remove(root, id);
}

BatchIndex::Node* BatchIndex::remove(Node* node, int id) {
    if (!node) return nullptr;
    if (id < node->batch->id) {
        node->left = remove(node->left, id);
    } else if (id > node->batch->id) {
        node->right = remove(node->right, id);
    } else if (!node->left || !node->right) {
        // A leaf returns nullptr. A one-child node returns that child.
        Node* child = node->left ? node->left : node->right;
        delete node;
        return child;
    } else {
        // With two children, replace this key with the smallest key on the right.
        Node* successor = node->right;
        while (successor->left) successor = successor->left;
        node->batch = successor->batch;
        node->right = remove(node->right, successor->batch->id);
    }
    return node;
}

void BatchIndex::collect(const Node* node, bool preorder, std::vector<const Batch*>& result) {
    if (!node) return;
    if (preorder) result.push_back(node->batch);
    collect(node->left, preorder, result);
    if (!preorder) result.push_back(node->batch);
    collect(node->right, preorder, result);
}

std::vector<const Batch*> BatchIndex::records(bool preorder) const {
    std::vector<const Batch*> result;
    collect(root, preorder, result);
    return result;
}
