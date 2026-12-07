#include "Structures.h"

#include <iostream>
#include <sstream>

namespace {

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    const std::string::size_type first = line.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        return "";
    }
    const std::string::size_type last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

bool parseNumber(const std::string& text, int& result) {
    if (text.empty() || text.front() == '+') {
        return false;
    }
    std::istringstream input(text);
    if (!(input >> result)) {
        return false;
    }
    return input.eof();
}

int positiveNumber(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        if (!std::cin) {
            return 0;
        }
        int value = 0;
        if (parseNumber(line, value) && value > 0) {
            return value;
        }
        std::cout << "Enter a positive whole number.\n";
    }
}

bool validDate(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    const int year = std::stoi(text.substr(0, 4));
    const int month = std::stoi(text.substr(5, 2));
    const int day = std::stoi(text.substr(8, 2));
    const int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    int days = monthDays[month - 1];
    if (month == 2 && leapYear) {
        days++;
    }
    return day <= days;
}

std::string readDate(const std::string& prompt) {
    while (true) {
        std::string date = readLine(prompt);
        if (!std::cin || validDate(date)) {
            return date;
        }
        std::cout << "Enter a valid date (YYYY-MM-DD).\n";
    }
}

bool readBatch(int id, Batch& batch) {
    batch.id = id;
    batch.name = readLine("Food name: ");
    while (std::cin && batch.name.empty()) {
        std::cout << "Food name is required.\n";
        batch.name = readLine("Food name: ");
    }
    if (!std::cin) {
        return false;
    }

    batch.quantity = positiveNumber("Quantity: ");
    if (!std::cin) {
        return false;
    }

    batch.expiry = readDate("Expiry date (YYYY-MM-DD): ");
    return !batch.expiry.empty();
}

void insertionSort(const Batch* records[], int count) {
    for (int i = 1; i < count; ++i) {
        const Batch* key = records[i];
        int j = i - 1;
        while (j >= 0 && (records[j]->expiry > key->expiry ||
               (records[j]->expiry == key->expiry && records[j]->id > key->id))) {
            records[j + 1] = records[j];
            --j;
        }
        records[j + 1] = key;
    }
}

class Application {
    BatchList stock;
    BatchIndex index;
    Queue waiting;
    Stack removed;

    Batch* findBatch() {
        int id = positiveNumber("Batch ID: ");
        if (!std::cin) {
            return nullptr;
        }
        Batch* batch = index.search(id);
        if (!batch) {
            std::cout << "Batch not found.\n";
        }
        return batch;
    }

    void add() {
        const int id = positiveNumber("New batch ID: ");
        if (index.search(id)) {
            std::cout << "Duplicate batch ID.\n";
            return;
        }
        if (!std::cin) {
            return;
        }
        Batch newBatch;
        if (!readBatch(id, newBatch)) {
            return;
        }
        Batch& batch = stock.insert(newBatch);
        try {
            index.insert(batch);
        } catch (...) {
            stock.erase(id);
            throw;
        }
        std::cout << "Added #" << id << ".\n";
    }

    void update() {
        Batch* batch = findBatch();
        if (!batch) {
            return;
        }
        Batch replacement;
        if (!readBatch(batch->id, replacement)) {
            return;
        }
        if (batch->status == "Pending") {
            replacement.status = "Pending";
        }
        batch->name.swap(replacement.name);
        batch->expiry.swap(replacement.expiry);
        batch->status.swap(replacement.status);
        batch->quantity = replacement.quantity;
        std::cout << "Updated #" << batch->id << ".\n";
    }

    void removeBatch(const Batch& batch, bool fromInspection) {
        const int id = batch.id;
        Batch snapshot = batch;
        if (fromInspection) {
            snapshot.status = "Expired";
        } else {
            snapshot.status = "Manually removed";
        }
        removed.push(snapshot);
        if (fromInspection) {
            waiting.dequeue();
        } else if (batch.status == "Pending") {
            waiting.cancel(id);
        }
        index.erase(id);
        stock.erase(id);
        std::cout << "Removed #" << id << " and recorded it in removal history.\n";
    }

    void enqueue() {
        Batch* batch = findBatch();
        if (!batch) {
            return;
        }
        if (batch->status == "Pending") {
            std::cout << "Batch already queued.\n";
            return;
        }
        std::string pending = "Pending";
        waiting.enqueue(batch->id);
        batch->status.swap(pending);
        std::cout << "Queued #" << batch->id << ".\n";
    }

    void showNext() const {
        if (waiting.isEmpty()) {
            std::cout << "Inspection queue is empty.\n";
            return;
        }
        std::cout << "Next for inspection: ";
        int id = *waiting.front();
        const Batch* batch = index.search(id);
        printBatch(*batch);
    }

    void inspect() {
        if (waiting.isEmpty()) {
            std::cout << "Inspection queue is empty.\n";
            return;
        }
        int id = *waiting.front();
        Batch& batch = *index.search(id);
        const std::string date = readDate("Inspection date (YYYY-MM-DD): ");
        if (!std::cin) {
            return;
        }
        if (batch.expiry < date) {
            std::cout << "Inspection: expired.\n";
            removeBatch(batch, true);
            return;
        }
        batch.status = "Passed";
        waiting.dequeue();
        std::cout << "Inspection: #" << batch.id << " passed and remains in stock.\n";
    }

    void history(bool acknowledge) {
        if (removed.isEmpty()) {
            std::cout << "Removal history is empty.\n";
            return;
        }
        std::cout << "Latest removal: ";
        printBatch(*removed.top());
        if (acknowledge) {
            removed.pop();
            std::cout << "Removal acknowledged.\n";
        }
    }

    void display(int choice) const {
        if (stock.size() == 0) {
            std::cout << "Stock is empty.\n";
            return;
        }
        if (choice == 11) {
            std::cout << "ID inorder:\n";
            index.printInorder();
        } else if (choice == 12) {
            std::cout << "ID preorder:\n";
            index.printPreorder();
        } else if (choice == 13) {
            const int count = stock.size();
            const Batch** records = new const Batch*[count];
            stock.copyTo(records);
            insertionSort(records, count);
            std::cout << "Stock by expiry (insertion sort):\n";
            for (int i = 0; i < count; ++i) {
                printBatch(*records[i]);
            }
            delete[] records;
        } else {
            std::cout << "Stock list:\n";
            stock.printList();
        }
    }

    void counts() const {
        std::cout << "Stock: " << stock.size() << " | Queue: " << waiting.size()
                  << " | Removal history: " << removed.size() << '\n';
    }

public:
    void run() {
        std::cout << "CS212 | Food Expiration Inspection System\n"
                  << " 1 Add batch         2 Update batch        3 Remove batch\n"
                  << " 4 Search by ID      5 Show stock          6 Queue for inspection\n"
                  << " 7 View queue front  8 Inspect next        9 View latest removal\n"
                  << "10 Acknowledge      11 ID inorder         12 ID preorder\n"
                  << "13 Sort by expiry   14 Counts             15 Search list by ID\n"
                  << " 0 Exit\n";

        while (std::cin) {
            std::string line = readLine("Choice: ");
            if (!std::cin) {
                break;
            }
            int choice = -1;
            if (!parseNumber(line, choice)) {
                choice = -1;
            }
            switch (choice) {
                case 0:
                    std::cout << "Goodbye.\n";
                    return;
                case 1:
                    add();
                    break;
                case 2:
                    update();
                    break;
                case 3: {
                    Batch* batch = findBatch();
                    if (batch != nullptr) {
                        removeBatch(*batch, false);
                    }
                    break;
                }
                case 4: {
                    const Batch* batch = findBatch();
                    if (batch != nullptr) {
                        printBatch(*batch);
                    }
                    break;
                }
                case 5:
                case 11:
                case 12:
                case 13:
                    display(choice);
                    break;
                case 6:
                    enqueue();
                    break;
                case 7:
                    showNext();
                    break;
                case 8:
                    inspect();
                    break;
                case 9:
                    history(false);
                    break;
                case 10:
                    history(true);
                    break;
                case 14:
                    counts();
                    break;
                case 15: {
                    const int id = positiveNumber("Batch ID: ");
                    if (!std::cin) {
                        break;
                    }
                    const Batch* batch = stock.search(id);
                    if (batch != nullptr) {
                        printBatch(*batch);
                    } else {
                        std::cout << "Batch not found.\n";
                    }
                    break;
                }
                default:
                    std::cout << "Invalid menu choice.\n";
            }
        }
    }
};

}

int main() {
    Application app;
    app.run();
    if (!std::cin) {
        std::cout << "\nInput closed. Goodbye.\n";
    }
    return 0;
}
