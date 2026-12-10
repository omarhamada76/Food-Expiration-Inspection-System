#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>

struct Batch
{
    int id;
    std::string name;
    int quantity;
    std::string expiry;
    std::string status = "Unscheduled";
};

struct Node
{
    Batch data;
    Node* next;
};

struct QueueNode
{
    int id;
    QueueNode* next;
};

struct TreeNode
{
    Node* item;
    TreeNode* left;
    TreeNode* right;

    TreeNode(Node* p)
    {
        item = p;
        left = right = nullptr;
    }
};


// Input and validation
std::string readLine(const std::string& prompt);
bool parseNumber(std::string text, int& value);
int positiveNumber(const std::string& prompt);
bool validDate(const std::string& text);
std::string readDate(const std::string& prompt);
bool readBatch(int id, Batch& batch);
void printBatch(const Batch& b);

// Linked list owns the stock records.
Node* searchList(int id);
int stockSize();
Node* addList(Batch b);
void deleteList(Node* p);

// Stack stores copies so history survives deletion.
bool stackEmpty();
int stackSize();
Node* peek();
void push(Batch b);
void pop();

// Queue
bool queueEmpty();
int queueSize();
int getFront();
void enqueue(int id);
void dequeue();
void removeQueue(int id);

// BST
Node* searchTree(TreeNode* r, int key);
TreeNode* insert(TreeNode* r, Node* p);
TreeNode* getSuccessor(TreeNode* curr);
TreeNode* delNode(TreeNode* r, int x);
void inorder(TreeNode* r);
void preorder(TreeNode* r);

// Sort a temporary array without changing the list or the queue.
void insertionSort(const Batch* arr[], int n);
Node* findBatch(bool useList = false);
void addBatch();
void updateBatch();
void removeBatch(Node* p, std::string reason);
void schedule();
void inspect(bool viewOnly);
void history(bool acknowledge);
void display(int choice);
void clearTree(TreeNode* r);
void clearAll();

#endif
