#include "Structures.h"

#include <iostream>
#include <string>
using namespace std;

int main() {
    int choice;
    do {
        cout << "\n===== Food Expiration Inspection System =====\n";
        cout << "1. Add a batch\n";
        cout << "2. Display all batches\n";
        cout << "3. Search a batch by ID\n";
        cout << "4. Update a batch\n";
        cout << "5. Delete a batch\n";
        cout << "6. Send a batch to the inspection queue\n";
        cout << "7. Inspect the next batch\n";
        cout << "8. Display the inspection queue\n";
        cout << "9. Display removed batches\n";
        cout << "10. Undo the last removal\n";
        cout << "11. Sort batches by expiry date\n";
        cout << "12. Display BST traversals\n";
        cout << "13. Show sizes\n";
        cout << "14. Exit\n";
        cout << "15. Search a batch by ID (Linked List)\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            addBatch();
            break;
        case 2:
            displayList();
            break;
        case 3:
            searchBatch();
            break;
        case 4:
            updateBatch();
            break;
        case 5:
            deleteBatch();
            break;
        case 6:
            sendToInspection();
            break;
        case 7:
            inspectNext();
            break;
        case 8:
            displayQueue();
            break;
        case 9:
            displayStack();
            break;
        case 10:
            undoRemoval();
            break;
        case 11:
            sortByExpiry();
            break;
        case 12:
            showTraversals();
            break;
        case 13:
            showSizes();
            break;
        case 14:
            cout << "Exiting program...\n";
            break;
        case 15:
            searchList();
            break;
        default:
            cout << "Invalid Choice! Please try again.\n";
        }
    } while (choice != 14);

    return 0;
}
