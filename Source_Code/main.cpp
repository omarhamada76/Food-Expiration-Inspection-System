#include "Structures.h"
#include <iostream>
using namespace std;

void menu()
{
    cout << "CS212 | Food Expiration Inspection System\n"
              << " 1 Add batch         2 Update batch        3 Remove batch\n"
              << " 4 Search by ID      5 Show stock          6 Queue for inspection\n"
              << " 7 View queue front  8 Inspect next        9 View latest removal\n"
              << "10 Acknowledge      11 ID inorder         12 ID preorder\n"
              << "13 Sort by expiry   14 Counts             15 Search list by ID\n"
              << " 0 Exit\n";

}

int main()
{
    int choice;
    Node* p;
    menu();
    while (cin)
    {
        string line = readLine("Choice: ");
        if (!cin)
            break;
        if (line == "?")
        {
            menu();
            continue;
        }
        if (!parseNumber(line, choice))
            choice = -1;
        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            addBatch();
            break;
        case 2:
            updateBatch();
            break;
        case 3:
            p = findBatch();
            if (p != NULL)
                removeBatch(p, "Manually removed");
            break;
        case 4:
        case 15:
            p = findBatch(choice == 15);
            if (p != NULL)
                printBatch(p->data);
            break;
        case 5:
        case 11:
        case 12:
        case 13:
            display(choice);
            break;
        case 6:
            schedule();
            break;
        case 7:
            inspect(true);
            break;
        case 8:
            inspect(false);
            break;
        case 9:
            history(false);
            break;
        case 10:
            history(true);
            break;
        case 14:
            cout << "Stock: " << stockSize() << " | Queue: " << queueSize()
                 << " | Removal history: " << stackSize() << endl;
            break;
        default:
            cout << "Invalid menu choice.\n";
        }
    }
    clearAll();
    if (!cin)
        cout << "\nInput closed. ";
    cout << "Goodbye.\n";
    return 0;
}
