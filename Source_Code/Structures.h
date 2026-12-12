#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>

struct node {
    int id;
    std::string name;
    int quantity;
    int expiryDate;
    node* next;

    node(int i, std::string n, int q, int e) {
        id = i;
        name = n;
        quantity = q;
        expiryDate = e;
        next = NULL;
    }
};

struct Node {
    int id;
    node* rec;
    Node *left, *right;

    Node(int i, node* r) {
        id = i;
        rec = r;
        left = right = NULL;
    }
};

int readNumber();
void addBatch();
void displayList();
void searchBatch();
void updateBatch();
void deleteBatch();
void sendToInspection();
void inspectNext();
void displayQueue();
void displayStack();
void undoRemoval();
void sortByExpiry();
void showTraversals();
void showSizes();

void searchList();

#endif
