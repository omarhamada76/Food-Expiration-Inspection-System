#include "Structures.h"

#include <iostream>

void printBatch(const Batch& batch) {
    std::cout << '#' << batch.id << " | " << batch.name << " | qty "
              << batch.quantity << " | expiry " << batch.expiry
              << " | " << batch.status << '\n';
}

Stack::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

void Stack::push(const Batch& batch) {
    Node* newNode = new Node{batch, nullptr};
    newNode->next = topNode;
    topNode = newNode;
    ++count;
}

bool Stack::pop() {
    if (isEmpty()) {
        return false;
    }
    Node* removed = topNode;
    topNode = topNode->next;
    delete removed;
    --count;
    return true;
}

const Batch* Stack::top() const {
    if (isEmpty()) {
        return nullptr;
    }
    return &topNode->batch;
}

Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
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
    if (isEmpty()) {
        return false;
    }
    Node* removed = frontNode;
    frontNode = frontNode->next;
    if (isEmpty()) {
        rearNode = nullptr;
    }
    delete removed;
    --count;
    return true;
}

const int* Queue::front() const {
    if (isEmpty()) {
        return nullptr;
    }
    return &frontNode->id;
}

bool Queue::cancel(int id) {
    if (isEmpty()) {
        return false;
    }
    if (frontNode->id == id) {
        return dequeue();
    }

    Node* previous = frontNode;
    while (previous->next && previous->next->id != id) {
        previous = previous->next;
    }
    Node* removed = previous->next;
    if (!removed) {
        return false;
    }
    previous->next = removed->next;
    if (removed == rearNode) {
        rearNode = previous;
    }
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
    if (!current) {
        return false;
    }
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
        if (node->batch.id == id) {
            return &node->batch;
        }
    }
    return nullptr;
}

void BatchList::printList() const {
    for (Node* node = head; node; node = node->next) {
        printBatch(node->batch);
    }
}

void BatchList::copyTo(const Batch* records[]) const {
    int i = 0;
    for (Node* node = head; node; node = node->next) {
        records[i] = &node->batch;
        i++;
    }
}

BatchIndex::~BatchIndex() {
    clear(root);
}

void BatchIndex::clear(Node* node) {
    if (!node) {
        return;
    }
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
    if (!node) {
        return nullptr;
    }
    if (id == node->batch->id) {
        return node->batch;
    }
    if (id < node->batch->id) {
        return search(node->left, id);
    }
    return search(node->right, id);
}

void BatchIndex::erase(int id) {
    root = remove(root, id);
}

BatchIndex::Node* BatchIndex::remove(Node* node, int id) {
    if (!node) {
        return nullptr;
    }
    if (id < node->batch->id) {
        node->left = remove(node->left, id);
    } else if (id > node->batch->id) {
        node->right = remove(node->right, id);
    } else if (!node->left || !node->right) {
        Node* child = node->left;
        if (child == nullptr) {
            child = node->right;
        }
        delete node;
        return child;
    } else {
        Node* successor = node->right;
        while (successor->left) {
            successor = successor->left;
        }
        node->batch = successor->batch;
        node->right = remove(node->right, successor->batch->id);
    }
    return node;
}

void BatchIndex::printInorder() const {
    printInorder(root);
}

void BatchIndex::printInorder(const Node* node) {
    if (!node) {
        return;
    }
    printInorder(node->left);
    printBatch(*node->batch);
    printInorder(node->right);
}

void BatchIndex::printPreorder() const {
    printPreorder(root);
}

void BatchIndex::printPreorder(const Node* node) {
    if (!node) {
        return;
    }
    printBatch(*node->batch);
    printPreorder(node->left);
    printPreorder(node->right);
}
