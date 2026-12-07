#include "Structures.h"

Stack::~Stack() {
    while (pop()) {}
}

void Stack::push(const Batch& batch) {
    Node* newNode = new Node{batch, nullptr};
    newNode->next = topNode;
    topNode = newNode;
    ++count;
}

bool Stack::pop() {
    if (isEmpty()) return false;
    Node* removed = topNode;
    topNode = topNode->next;
    delete removed;
    --count;
    return true;
}

const Batch* Stack::top() const {
    return topNode ? &topNode->batch : nullptr;
}

Queue::~Queue() {
    while (dequeue()) {}
}

void Queue::enqueue(int id) {
    Node* node = new Node{id, nullptr};
    if (isEmpty()) {
        frontNode = node;
    } else {
        rearNode->next = node;
    }
    rearNode = node;
    ++count;
}

bool Queue::dequeue() {
    if (isEmpty()) return false;
    Node* removed = frontNode;
    frontNode = frontNode->next;
    if (isEmpty()) rearNode = nullptr;
    delete removed;
    --count;
    return true;
}

const int* Queue::front() const {
    return frontNode ? &frontNode->id : nullptr;
}

bool Queue::cancel(int id) {
    if (isEmpty()) return false;
    if (frontNode->id == id) return dequeue();

    Node* previous = frontNode;
    while (previous->next && previous->next->id != id) {
        previous = previous->next;
    }
    Node* removed = previous->next;
    if (!removed) return false;
    previous->next = removed->next;
    if (removed == rearNode) rearNode = previous;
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
    Node* newNode = new Node{batch, nullptr};
    newNode->next = head;
    head = newNode;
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

void BatchList::traverse(void visit(const Batch&)) const {
    for (Node* node = head; node; node = node->next) {
        visit(node->batch);
    }
}

void BatchList::copyTo(const Batch* records[]) const {
    int i = 0;
    for (Node* node = head; node; node = node->next) {
        records[i++] = &node->batch;
    }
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
    bool inserted = false;
    root = insert(root, batch, inserted);
    return inserted;
}

BatchIndex::Node* BatchIndex::insert(Node* node, Batch& batch, bool& inserted) {
    if (!node) {
        Node* newNode = new Node{&batch};
        inserted = true;
        return newNode;
    }
    if (batch.id < node->batch->id) {
        node->left = insert(node->left, batch, inserted);
    } else if (batch.id > node->batch->id) {
        node->right = insert(node->right, batch, inserted);
    }
    return node;
}

Batch* BatchIndex::search(int id) const {
    return search(root, id);
}

Batch* BatchIndex::search(const Node* node, int id) {
    if (!node) return nullptr;
    if (id == node->batch->id) return node->batch;
    if (id < node->batch->id) return search(node->left, id);
    return search(node->right, id);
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

void BatchIndex::inorder(void visit(const Batch&)) const {
    inorder(root, visit);
}

void BatchIndex::inorder(const Node* node, void visit(const Batch&)) {
    if (!node) return;
    inorder(node->left, visit);
    visit(*node->batch);
    inorder(node->right, visit);
}

void BatchIndex::preorder(void visit(const Batch&)) const {
    preorder(root, visit);
}

void BatchIndex::preorder(const Node* node, void visit(const Batch&)) {
    if (!node) return;
    visit(*node->batch);
    preorder(node->left, visit);
    preorder(node->right, visit);
}
