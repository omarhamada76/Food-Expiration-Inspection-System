#include "Structures.h"

#include <charconv>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

struct InputClosed {};

std::string readLine(std::string_view prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    const auto first = line.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
}

bool parseNumber(std::string_view text, int& result) {
    const auto* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, result);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

int positiveNumber(std::string_view prompt) {
    while (true) {
        int value = 0;
        if (parseNumber(readLine(prompt), value) && value > 0) return value;
        std::cout << "Enter a positive whole number.\n";
    }
}

bool validDate(std::string_view text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') return false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (text[i] < '0' || text[i] > '9') return false;
    }
    int year, month, day;
    parseNumber(text.substr(0, 4), year);
    parseNumber(text.substr(5, 2), month);
    parseNumber(text.substr(8, 2), day);
    constexpr int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    const bool leapYear = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return day <= monthDays[month - 1] + (month == 2 && leapYear);
}

std::string readDate(std::string_view prompt) {
    while (true) {
        auto date = readLine(prompt);
        if (validDate(date)) return date;
        std::cout << "Enter a valid date (YYYY-MM-DD).\n";
    }
}

Batch readBatch(int id) {
    std::string name;
    do {
        name = readLine("Food name: ");
        if (name.empty()) std::cout << "Food name is required.\n";
    } while (name.empty());
    const int quantity = positiveNumber("Quantity: ");
    return {id, std::move(name), quantity, readDate("Expiry date (YYYY-MM-DD): ")};
}

void printBatch(const Batch& batch) {
    std::cout << '#' << batch.id << " | " << batch.name << " | qty "
              << batch.quantity << " | expiry " << batch.expiry
              << " | " << batch.status << '\n';
}

void insertionSort(std::vector<const Batch*>& batches) {
    for (std::size_t i = 1; i < batches.size(); ++i) {
        const auto* batch = batches[i];
        std::size_t gap = i;
        while (gap > 0 && (batches[gap - 1]->expiry > batch->expiry ||
               (batches[gap - 1]->expiry == batch->expiry &&
                batches[gap - 1]->id > batch->id))) {
            batches[gap] = batches[gap - 1];
            --gap;
        }
        batches[gap] = batch;
    }
}

class Application {
    BatchList stock;
    BatchIndex index;
    Queue waiting;
    Stack removed;

    Batch* findBatch() {
        auto* batch = index.search(positiveNumber("Batch ID: "));
        if (!batch) std::cout << "Batch not found.\n";
        return batch;
    }

    void add() {
        const int id = positiveNumber("New batch ID: ");
        if (index.search(id)) {
            std::cout << "Duplicate batch ID.\n";
            return;
        }
        auto& batch = stock.insert(readBatch(id));
        try {
            index.insert(batch);
        } catch (...) {
            stock.erase(id);
            throw;
        }
        std::cout << "Added #" << id << ".\n";
    }

    void update() {
        auto* batch = findBatch();
        if (!batch) return;
        auto replacement = readBatch(batch->id);
        if (batch->status == "Pending") replacement.status = "Pending";
        *batch = std::move(replacement);
        std::cout << "Updated #" << batch->id << ".\n";
    }

    void removeBatch(const Batch& batch, bool fromInspection) {
        const int id = batch.id;
        auto snapshot = batch;
        snapshot.status = fromInspection ? "Expired" : "Manually removed";
        removed.push(snapshot);
        if (fromInspection) waiting.dequeue();
        else if (batch.status == "Pending") waiting.cancel(id);
        index.erase(id);
        stock.erase(id);
        std::cout << "Removed #" << id << " and recorded it in removal history.\n";
    }

    void enqueue() {
        auto* batch = findBatch();
        if (!batch) return;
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
        printBatch(*index.search(*waiting.front()));
    }

    void inspect() {
        if (waiting.isEmpty()) {
            std::cout << "Inspection queue is empty.\n";
            return;
        }
        auto& batch = *index.search(*waiting.front());
        const auto date = readDate("Inspection date (YYYY-MM-DD): ");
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
        switch (choice) {
            case 5:
                std::cout << "Stock list:\n";
                stock.traverse(printBatch);
                break;
            case 11:
                std::cout << "ID inorder:\n";
                index.inorder(printBatch);
                break;
            case 12:
                std::cout << "ID preorder:\n";
                index.preorder(printBatch);
                break;
            case 13: {
                std::vector<const Batch*> batches;
                batches.reserve(stock.size());
                stock.traverse([&batches](const Batch& batch) { batches.push_back(&batch); });
                insertionSort(batches);
                std::cout << "Stock by expiry (insertion sort):\n";
                for (const auto* batch : batches) printBatch(*batch);
                break;
            }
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

        while (true) {
            int choice = -1;
            if (!parseNumber(readLine("Choice: "), choice)) choice = -1;
            switch (choice) {
                case 0: std::cout << "Goodbye.\n"; return;
                case 1: add(); break;
                case 2: update(); break;
                case 3: if (auto* batch = findBatch()) removeBatch(*batch, false); break;
                case 4: if (const auto* batch = findBatch()) printBatch(*batch); break;
                case 5: case 11: case 12: case 13: display(choice); break;
                case 6: enqueue(); break;
                case 7: showNext(); break;
                case 8: inspect(); break;
                case 9: history(false); break;
                case 10: history(true); break;
                case 14: counts(); break;
                case 15: {
                    const int id = positiveNumber("Batch ID: ");
                    if (const auto* batch = stock.search(id)) printBatch(*batch);
                    else std::cout << "Batch not found.\n";
                    break;
                }
                default: std::cout << "Invalid menu choice.\n";
            }
        }
    }
};

}  // namespace

int main() {
    try {
        Application app;
        app.run();
    } catch (const InputClosed&) {
        std::cout << "\nInput closed. Goodbye.\n";
    }
}
