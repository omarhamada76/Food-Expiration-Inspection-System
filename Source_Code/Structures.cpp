#include "Structures.h"
#include <iostream>
#include <limits>
using namespace std;

Node* head = NULL;
Node* top = NULL;
QueueNode* front = NULL;
QueueNode* rear = NULL;
TreeNode* root = NULL;

// Input and validation
string readLine(const string& prompt)
{
    cout << prompt << flush;
    string line;
    if (!getline(cin, line))
    {
        return "";
    }
    const string::size_type first = line.find_first_not_of(" \t\r");
    if (first == string::npos)
    {
        return "";
    }
    const string::size_type last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

bool parseNumber(string text, int& value)
{
    if (text.empty())
        return false;

    value = 0;
    for (char ch : text)
    {
        if (ch < '0' || ch > '9')
            return false;
        int digit = ch - '0';
        if (value > (numeric_limits<int>::max() - digit) / 10)
            return false;
        value = value * 10 + digit;
    }
    return true;
}

int positiveNumber(const string& prompt)
{
    while (true)
    {
        string line = readLine(prompt);
        if (!cin)
        {
            return 0;
        }
        int value = 0;
        if (parseNumber(line, value) && value > 0)
        {
            return value;
        }
        cout << "Enter a positive whole number.\n";
    }
}

bool validDate(const string& text)
{
    if (text.size() != 10 || text[4] != '-' || text[7] != '-')
    {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i)
    {
        if (i == 4 || i == 7)
        {
            continue;
        }
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }
    const int year = stoi(text.substr(0, 4));
    const int month = stoi(text.substr(5, 2));
    const int day = stoi(text.substr(8, 2));
    const int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 1 || month < 1 || month > 12 || day < 1)
    {
        return false;
    }
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    int days = monthDays[month - 1];
    if (month == 2 && leapYear)
    {
        days++;
    }
    return day <= days;
}

string readDate(const string& prompt)
{
    while (true)
    {
        string date = readLine(prompt);
        if (!cin || validDate(date))
        {
            return date;
        }
        cout << "Enter a valid date (YYYY-MM-DD).\n";
    }
}

bool readBatch(int id, Batch& batch)
{
    batch.id = id;
    batch.name = readLine("Food name: ");
    while (cin && batch.name.empty())
    {
        cout << "Food name is required.\n";
        batch.name = readLine("Food name: ");
    }
    if (!cin)
    {
        return false;
    }

    batch.quantity = positiveNumber("Quantity: ");
    if (!cin)
    {
        return false;
    }

    batch.expiry = readDate("Expiry date (YYYY-MM-DD): ");
    return !batch.expiry.empty();
}

void printBatch(const Batch& b)
{
    cout << "#" << b.id << " | " << b.name << " | qty " << b.quantity
         << " | expiry " << b.expiry << " | " << b.status << endl;
}

// Linked list owns the stock records.
Node* searchList(int id)
{
    Node* p = head;
    while (p != NULL && p->data.id != id)
        p = p->next;
    return p;
}

int stockSize()
{
    int count = 0;
    for (Node* p = head; p != NULL; p = p->next)
        count++;
    return count;
}

Node* addList(Batch b)
{
    Node* n = new Node;
    n->data = b;
    n->next = NULL;

    if (head == NULL)
        head = n;
    else
    {
        Node* p = head;
        while (p->next != NULL)
            p = p->next;
        p->next = n;
    }
    return n;
}

void deleteList(Node* p)
{
    if (p == head)
        head = head->next;
    else
    {
        Node* prev = head;
        while (prev->next != p)
            prev = prev->next;
        prev->next = p->next;
    }
    delete p;
}

// Stack stores copies so history survives deletion.
bool stackEmpty()
{
    return top == NULL;
}

int stackSize()
{
    int count = 0;
    Node* p = top;
    while (p != NULL)
    {
        count++;
        p = p->next;
    }
    return count;
}

Node* peek()
{
    return top;
}

void push(Batch b)
{
    Node* n = new Node;
    n->data = b;
    n->next = top;
    top = n;
}

void pop()
{
    if (stackEmpty())
        return;

    Node* temp = top;
    top = top->next;
    delete temp;
}

// Queue

bool queueEmpty()
{
    return front == NULL;
}

int queueSize()
{
    int count = 0;
    QueueNode* p = front;
    while (p != NULL)
    {
        count++;
        p = p->next;
    }
    return count;
}

int getFront()
{
    if (queueEmpty())
        return -1;
    return front->id;
}

void enqueue(int id)
{
    QueueNode* n = new QueueNode;
    n->id = id;
    n->next = NULL;

    if (queueEmpty())
        front = n;
    else
        rear->next = n;

    rear = n;
}

void dequeue()
{
    if (queueEmpty())
        return;

    QueueNode* temp = front;
    front = front->next;
    delete temp;

    if (front == NULL)
        rear = NULL;
}

void removeQueue(int id)
{
    if (queueEmpty())
        return;

    if (getFront() == id)
    {
        dequeue();
        return;
    }

    QueueNode* p = front;
    while (p->next != NULL && p->next->id != id)
        p = p->next;

    if (p->next == NULL)
        return;

    QueueNode* temp = p->next;
    p->next = temp->next;

    if (temp == rear)
        rear = p;

    delete temp;
}

// BST

Node* searchTree(TreeNode* r, int key)
{
    if (r == NULL)
        return NULL;
    if (key == r->item->data.id)
        return r->item;
    if (key > r->item->data.id)
        return searchTree(r->right, key);
    return searchTree(r->left, key);
}

TreeNode* insert(TreeNode* r, Node* p)
{
    if (r == NULL)
        return new TreeNode(p);

    if (p->data.id < r->item->data.id)
        r->left = insert(r->left, p);
    else if (p->data.id > r->item->data.id)
        r->right = insert(r->right, p);

    return r;
}

TreeNode* getSuccessor(TreeNode* curr)
{
    curr = curr->right;
    while (curr->left != NULL)
        curr = curr->left;
    return curr;
}

TreeNode* delNode(TreeNode* r, int x)
{
    if (r == NULL)
        return NULL;

    if (x < r->item->data.id)
        r->left = delNode(r->left, x);
    else if (x > r->item->data.id)
        r->right = delNode(r->right, x);
    else
    {
        if (r->left == NULL)
        {
            TreeNode* temp = r->right;
            delete r;
            return temp;
        }
        if (r->right == NULL)
        {
            TreeNode* temp = r->left;
            delete r;
            return temp;
        }

        TreeNode* succ = getSuccessor(r);
        r->item = succ->item;
        r->right = delNode(r->right, succ->item->data.id);
    }
    return r;
}

void inorder(TreeNode* r)
{
    if (r == NULL)
        return;

    inorder(r->left);
    printBatch(r->item->data);
    inorder(r->right);
}

void preorder(TreeNode* r)
{
    if (r == NULL)
        return;

    printBatch(r->item->data);
    preorder(r->left);
    preorder(r->right);
}

// Sort a temporary array without changing the list or the queue.
void insertionSort(const Batch* arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        const Batch* key = arr[i];
        int j = i - 1;
        while (j >= 0 && (arr[j]->expiry > key->expiry ||
               (arr[j]->expiry == key->expiry && arr[j]->id > key->id)))
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

Node* findBatch(bool useList)
{
    int id = positiveNumber("Batch ID: ");
    if (!cin)
        return NULL;

    Node* p;
    if (useList)
        p = searchList(id);
    else
        p = searchTree(root, id);

    if (p == NULL)
        cout << "Batch not found.\n";
    return p;
}

void addBatch()
{
    int id = positiveNumber("New batch ID: ");
    if (!cin)
        return;
    if (searchTree(root, id) != NULL)
    {
        cout << "Duplicate batch ID.\n";
        return;
    }

    Batch b;
    if (!readBatch(id, b))
        return;
    Node* p = addList(b);
    root = insert(root, p);
    cout << "Added #" << id << ".\n";
}

void updateBatch()
{
    Node* p = findBatch();
    if (p == NULL)
        return;

    Batch b;
    if (!readBatch(p->data.id, b))
        return;
    if (p->data.status == "Pending")
        b.status = "Pending";
    p->data = b;
    cout << "Updated #" << b.id << ".\n";
}

void removeBatch(Node* p, string reason)
{
    int id = p->data.id;
    if (p->data.status == "Pending")
        removeQueue(id);

    p->data.status = reason;
    push(p->data);

    // Remove the tree reference before freeing the list node.
    root = delNode(root, id);
    deleteList(p);
    cout << "Removed #" << id << " and recorded it in removal history.\n";
}

void schedule()
{
    Node* p = findBatch();
    if (p == NULL)
        return;
    if (p->data.status == "Pending")
    {
        cout << "Batch already queued.\n";
        return;
    }
    enqueue(p->data.id);
    p->data.status = "Pending";
    cout << "Queued #" << p->data.id << ".\n";
}

void inspect(bool viewOnly)
{
    if (queueEmpty())
    {
        cout << "Inspection queue is empty.\n";
        return;
    }

    Node* p = searchTree(root, getFront());
    if (viewOnly)
    {
        cout << "Next for inspection: ";
        printBatch(p->data);
        return;
    }

    string date = readDate("Inspection date (YYYY-MM-DD): ");
    if (!cin)
        return;

    // Fixed-width dates sort in calendar order. Equality passes.
    if (p->data.expiry < date)
    {
        cout << "Inspection: expired.\n";
        removeBatch(p, "Expired");
    }
    else
    {
        dequeue();
        p->data.status = "Passed";
        cout << "Inspection: #" << p->data.id << " passed and remains in stock.\n";
    }
}

void history(bool acknowledge)
{
    if (stackEmpty())
    {
        cout << "Removal history is empty.\n";
        return;
    }
    cout << "Latest removal: ";
    printBatch(peek()->data);
    if (acknowledge)
    {
        pop();
        cout << "Removal acknowledged.\n";
    }
}

void display(int choice)
{
    if (head == NULL)
    {
        cout << "Stock is empty.\n";
        return;
    }

    if (choice == 5)
    {
        cout << "Stock list:\n";
        for (Node* p = head; p != NULL; p = p->next)
            printBatch(p->data);
    }
    else if (choice == 11)
    {
        cout << "ID inorder:\n";
        inorder(root);
    }
    else if (choice == 12)
    {
        cout << "ID preorder:\n";
        preorder(root);
    }
    else
    {
        int n = stockSize();
        const Batch** records = new const Batch*[n];
        int i = 0;
        for (Node* p = head; p != NULL; p = p->next)
            records[i++] = &p->data;

        insertionSort(records, n);
        cout << "Stock by expiry (insertion sort):\n";
        for (i = 0; i < n; i++)
            printBatch(*records[i]);
        delete[] records;
    }
}

void clearTree(TreeNode* r)
{
    if (r == NULL)
        return;
    clearTree(r->left);
    clearTree(r->right);
    delete r;
}

void clearAll()
{
    clearTree(root);
    root = NULL;
    while (head != NULL)
        deleteList(head);
    while (!queueEmpty())
        dequeue();
    while (!stackEmpty())
        pop();
}
