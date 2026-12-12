# Food Expiration Inspection System

CS212 Data Structures, Project 150

This C++17 console application tracks food batches, processes inspections in FIFO order, and restores expired batches in LIFO order. It uses a singly linked list for stock, a binary search tree for ID lookup, a circular array queue for inspections, and an array-backed stack for expired removals. The expiry view uses bubble sort.

## Build and run

**macOS or Linux**

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic Source_Code/main.cpp Source_Code/Structures.cpp -o build/food_inspection
./build/food_inspection
python3 Tests/run_tests.py ./build/food_inspection
```

**Windows PowerShell with MinGW**

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic Source_Code/main.cpp Source_Code/Structures.cpp -o build/food_inspection.exe
.\build\food_inspection.exe
python Tests/run_tests.py .\build\food_inspection.exe
```

In VS Code on macOS or Linux, use the **CS212: Build** task. In Visual Studio, add the three files from `Source_Code` to an empty C++ project and run with Ctrl+F5. Python 3 is required for the test runner.

## Try an inspection

1. Choose **1** and add batch **40**, **Yogurt**, quantity **12**, expiry **20261206**.
2. Choose **6** and queue batch **40**. Choose **8** to display the queue.
3. Choose **7** and enter **20261207**. The program removes the expired batch from stock and saves it on the removal stack.
4. Choose **9** to view the removed record, **10** to restore it, **13** to see counts, or **14** to exit.

Enter food names as a single word and dates as `YYYYMMDD`. A batch stays in stock if inspected on its expiry date. Use **11** to view batches by expiry and **12** to see inorder and preorder BST traversals. Stock holds up to 100 records. The inspection queue and removal stack each have 10 slots. Data is held in memory for the current session.

## Source and verification

- [Structures.h](Source_Code/Structures.h) defines the node types and declares shared functions.
- [Structures.cpp](Source_Code/Structures.cpp) implements the inventory, data structures and inspection operations.
- [main.cpp](Source_Code/main.cpp) displays the menu and dispatches commands.
- [Regression tests and transcripts](Tests) cover inspection, sorting, validation, undo, queued updates, BST deletion and circular queue wraparound. [Latest results](Tests/results.txt)
- [Console screenshots](Screenshots) show the menu and the add, display, search, update and delete operations.
- [Project report (PDF)](Report/CS212_Food_Expiration_Inspection_System_Report.pdf)
