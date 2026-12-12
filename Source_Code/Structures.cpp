#include "Structures.h"

#include <iostream>
#include <string>
using namespace std;

const int maxBatches = 100;
const int queueN = 10;
const int stackN = 10;

node* head = NULL;
int listCount = 0;
Node* bstRoot = NULL;

int queueArr[queueN];
int front = -1, rear = -1;

int stackId[stackN];
string stackName[stackN];
int stackQuantity[stackN];
int stackExpiry[stackN];
int top = -1;

Node* insertBST(Node* root, int key, node* rec) {
    if (root == NULL)
        return new Node(key, rec);
    if (key < root->id)
        root->left = insertBST(root->left, key, rec);
    else
        root->right = insertBST(root->right, key, rec);
    return root;
}

node* searchBST(Node* root, int key) {
    if (root == NULL)
        return NULL;
    if (root->id == key)
        return root->rec;
    if (key > root->id)
        return searchBST(root->right, key);
    else
        return searchBST(root->left, key);
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == NULL)
        return root;

    if (root->id > x)
        root->left = delNode(root->left, x);
    else if (root->id < x)
        root->right = delNode(root->right, x);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* succ = getSuccessor(root);
        root->id = succ->id;
        root->rec = succ->rec;
        root->right = delNode(root->right, succ->id);
    }
    return root;
}

void inorderTraversal(Node* root) {
    if (root == NULL)
        return;
    inorderTraversal(root->left);
    cout << root->id << " ";
    inorderTraversal(root->right);
}

void preorderTraversal(Node* root) {
    if (root == NULL)
        return;
    cout << root->id << " ";
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

void printBatch(const node* p) {
    cout << "ID: " << p->id << " | Name: " << p->name << " | Quantity: " << p->quantity << " | Expiry: " << p->expiryDate << endl;
}

node* insertAtEnd(int id, string name, int quantity, int expiryDate) {
    node* newNode = new node(id, name, quantity, expiryDate);
    if (head == NULL) {
        head = newNode;
    }
    else {
        node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    listCount++;
    return newNode;
}

void deleteFromList(int id) {
    node* temp = head;
    node* prev = NULL;
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        return;
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    delete temp;
    listCount--;
}

void displayList() {
    if (head == NULL) {
        cout << "No batches in stock.\n";
        return;
    }
    cout << "Stock batches:\n";
    node* temp = head;
    while (temp != NULL) {
        printBatch(temp);
        temp = temp->next;
    }
}

bool isQueueEmpty() {
    return (front == -1);
}

bool isQueueFull() {
    return ((rear + 1) % queueN == front);
}

void enqueue(int id) {
    if (isQueueFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }
    if (front == -1) {
        front = rear = 0;
    }
    else {
        rear = (rear + 1) % queueN;
    }
    queueArr[rear] = id;
}

void dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return;
    }
    if (front == rear) {
        front = rear = -1;
    }
    else {
        front = (front + 1) % queueN;
    }
}

int peek() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty\n";
        return -1;
    }
    return queueArr[front];
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    if (rear >= front)
        return rear - front + 1;
    return queueN - front + rear + 1;
}

bool isInQueue(int id) {
    if (isQueueEmpty())
        return false;
    int i = front;
    while (true) {
        if (queueArr[i] == id)
            return true;
        if (i == rear)
            break;
        i = (i + 1) % queueN;
    }
    return false;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }
    cout << "Batches awaiting inspection (front to rear):\n";
    int i = front;
    while (true) {
        printBatch(searchBST(bstRoot, queueArr[i]));
        if (i == rear)
            break;
        i = (i + 1) % queueN;
    }
}

bool isStackEmpty() {
    return (top == -1);
}

bool isStackFull() {
    return (top == stackN - 1);
}

int stackSize() {
    return top + 1;
}

void push(int id, string name, int quantity, int expiryDate) {
    if (isStackFull()) {
        cout << "Stack Overflow! Cannot push batch.\n";
        return;
    }
    top++;
    stackId[top] = id;
    stackName[top] = name;
    stackQuantity[top] = quantity;
    stackExpiry[top] = expiryDate;
}

void pop() {
    if (isStackEmpty()) {
        cout << "Stack Underflow! Cannot pop batch.\n";
        return;
    }
    top--;
}

int peekStack() {
    if (isStackEmpty()) {
        cout << "Stack is empty!\n";
        return -1;
    }
    return stackId[top];
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "No removed batches.\n";
        return;
    }
    cout << "Removed batches (last removed first):\n";
    for (int i = top; i >= 0; i--) {
        cout << "ID: " << stackId[i] << " | Name: " << stackName[i] << " | Quantity: " << stackQuantity[i] << " | Expiry: " << stackExpiry[i] << endl;
    }
}

int readNumber() {
    string s;
    cin >> s;
    int len = s.length();
    if (len == 0 || len > 9)
        return -1;
    int num = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9')
            return -1;
        num = num * 10 + (s[i] - '0');
    }
    return num;
}

bool isValidDate(int date) {
    int year = date / 10000;
    int month = (date / 100) % 100;
    int day = date % 100;
    if (year < 2000 || year > 2100)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    return true;
}

void addBatch() {
    int id, quantity, expiryDate;
    string name;
    if (listCount >= maxBatches) {
        cout << "Stock is full. Cannot add more batches.\n";
        return;
    }
    cout << "Enter batch ID: ";
    id = readNumber();
    if (id <= 0) {
        cout << "Invalid ID. Enter a positive number.\n";
        return;
    }
    if (searchBST(bstRoot, id) != NULL) {
        cout << "Duplicate ID. This batch already exists.\n";
        return;
    }
    cout << "Enter food name (one word): ";
    cin >> name;
    cout << "Enter quantity: ";
    quantity = readNumber();
    if (quantity <= 0) {
        cout << "Invalid quantity. Enter a positive number.\n";
        return;
    }
    cout << "Enter expiry date (YYYYMMDD): ";
    expiryDate = readNumber();
    if (!isValidDate(expiryDate)) {
        cout << "Invalid date.\n";
        return;
    }
    node* p = insertAtEnd(id, name, quantity, expiryDate);
    bstRoot = insertBST(bstRoot, id, p);
    cout << "Batch added successfully.\n";
}

void searchBatch() {
    int id;
    cout << "Enter batch ID to search: ";
    id = readNumber();
    node* p = searchBST(bstRoot, id);
    if (p == NULL) {
        cout << "Batch not found.\n";
        return;
    }
    printBatch(p);
}

void updateBatch() {
    int id, quantity, expiryDate;
    string name;
    cout << "Enter batch ID to update: ";
    id = readNumber();
    node* p = searchBST(bstRoot, id);
    if (p == NULL) {
        cout << "Batch not found.\n";
        return;
    }
    cout << "Current data:\n";
    printBatch(p);
    cout << "Enter new food name (one word): ";
    cin >> name;
    cout << "Enter new quantity: ";
    quantity = readNumber();
    if (quantity <= 0) {
        cout << "Invalid quantity. Enter a positive number.\n";
        return;
    }
    cout << "Enter new expiry date (YYYYMMDD): ";
    expiryDate = readNumber();
    if (!isValidDate(expiryDate)) {
        cout << "Invalid date.\n";
        return;
    }
    p->name = name;
    p->quantity = quantity;
    p->expiryDate = expiryDate;
    cout << "Batch updated successfully.\n";
}

void deleteBatch() {
    int id;
    cout << "Enter batch ID to delete: ";
    id = readNumber();
    node* p = searchBST(bstRoot, id);
    if (p == NULL) {
        cout << "Batch not found.\n";
        return;
    }
    if (isInQueue(id)) {
        cout << "Batch is awaiting inspection. Cannot delete it now.\n";
        return;
    }
    bstRoot = delNode(bstRoot, id);
    deleteFromList(id);
    cout << "Batch deleted successfully.\n";
}

void sendToInspection() {
    int id;
    cout << "Enter batch ID to send for inspection: ";
    id = readNumber();
    if (searchBST(bstRoot, id) == NULL) {
        cout << "Batch not found.\n";
        return;
    }
    if (isInQueue(id)) {
        cout << "Batch is already awaiting inspection.\n";
        return;
    }
    if (isQueueFull()) {
        cout << "Inspection queue is full.\n";
        return;
    }
    enqueue(id);
    cout << "Batch added to the inspection queue.\n";
}

void inspectNext() {
    int today;
    if (isQueueEmpty()) {
        cout << "No batches awaiting inspection.\n";
        return;
    }
    cout << "Enter today's date (YYYYMMDD): ";
    today = readNumber();
    if (!isValidDate(today)) {
        cout << "Invalid date.\n";
        return;
    }
    int id = peek();
    node* p = searchBST(bstRoot, id);
    cout << "Inspecting batch:\n";
    printBatch(p);
    if (p->expiryDate < today) {
        if (isStackFull()) {
            cout << "Removed batches stack is full. Cannot remove this batch now.\n";
            return;
        }
        push(p->id, p->name, p->quantity, p->expiryDate);
        dequeue();
        bstRoot = delNode(bstRoot, id);
        deleteFromList(id);
        cout << "Batch is expired. It was removed from stock.\n";
    }
    else {
        dequeue();
        cout << "Batch is not expired. It stays in stock.\n";
    }
}

void undoRemoval() {
    if (isStackEmpty()) {
        cout << "No removed batches to restore.\n";
        return;
    }
    if (listCount >= maxBatches) {
        cout << "Stock is full. Cannot restore batch.\n";
        return;
    }
    int id = peekStack();
    if (searchBST(bstRoot, id) != NULL) {
        cout << "Cannot restore. A batch with ID " << id << " already exists in stock.\n";
        return;
    }
    node* p = insertAtEnd(stackId[top], stackName[top], stackQuantity[top], stackExpiry[top]);
    bstRoot = insertBST(bstRoot, id, p);
    pop();
    cout << "Last removed batch was restored to stock.\n";
}

void sortByExpiry() {
    if (head == NULL) {
        cout << "No batches to sort.\n";
        return;
    }
    int idArr[maxBatches];
    int expiryArr[maxBatches];
    node* temp = head;
    for (int i = 0; i < listCount; i++) {
        idArr[i] = temp->id;
        expiryArr[i] = temp->expiryDate;
        temp = temp->next;
    }
    for (int i = 0; i < listCount - 1; i++) {
        for (int j = 0; j < listCount - i - 1; j++) {
            if (expiryArr[j] > expiryArr[j + 1]) {
                int t1 = expiryArr[j];
                expiryArr[j] = expiryArr[j + 1];
                expiryArr[j + 1] = t1;
                int t2 = idArr[j];
                idArr[j] = idArr[j + 1];
                idArr[j + 1] = t2;
            }
        }
    }
    cout << "Batches sorted by expiry date (earliest first):\n";
    for (int i = 0; i < listCount; i++) {
        printBatch(searchBST(bstRoot, idArr[i]));
    }
}

void showTraversals() {
    if (bstRoot == NULL) {
        cout << "BST is empty.\n";
        return;
    }
    cout << "Inorder: ";
    inorderTraversal(bstRoot);
    cout << endl;
    cout << "Preorder: ";
    preorderTraversal(bstRoot);
    cout << endl;
}

void showSizes() {
    cout << "Batches in stock: " << listCount << endl;
    cout << "Batches awaiting inspection: " << queueSize() << endl;
    cout << "Removed batches: " << stackSize() << endl;
    if (head == NULL)
        cout << "Stock is empty.\n";
    if (isQueueEmpty())
        cout << "Inspection queue is empty.\n";
    if (isStackEmpty())
        cout << "Removed batches stack is empty.\n";
}

void searchList() {
    if (head == NULL) {
        cout << "Linked List is empty. No batches to search.\n";
        return;
    }

    cout << "Enter batch ID to search in the Linked List: ";
    int id = readNumber();
    if (id <= 0) {
        cout << "Invalid ID. Enter a positive number.\n";
        return;
    }

    const node* current = head;
    while (current != NULL && current->id != id) {
        current = current->next;
    }

    if (current == NULL) {
        cout << "Batch not found in the Linked List.\n";
        return;
    }

    printBatch(current);
}
