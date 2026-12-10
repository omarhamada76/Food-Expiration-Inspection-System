# Food Expiration Inspection System

CS212 Data Structures, Project 150

This C++17 console application records food batches, schedules FIFO inspections, and keeps a LIFO history of removed batches. It implements a singly linked list, a linked queue and stack, an unbalanced binary search tree, and insertion sort.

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

In VS Code on macOS or Linux, run the **CS212: Build** task. The **CS212: Debug (CodeLLDB)** configuration uses the same build and requires the CodeLLDB extension.

In Visual Studio, add the three files in `Source_Code` to an empty C++ project and run with Ctrl+F5. Python 3 is needed only for the test runner.

## Try an inspection

1. Choose **1** and add batch **40**, **Yogurt**, quantity **12**, expiry **2026-12-06**.
2. Choose **6** and queue batch **40**. Choose **7** to preview the front of the queue.
3. Choose **8** and enter **2026-12-07**. The program removes the expired batch.
4. Choose **9** to review the removal, **14** for counts, or **0** to exit.

A batch passes on its expiry date. Option **10** permanently discards the latest removal entry. Option **13** displays batches by expiry and then by ID without changing the inspection queue. Option **15** searches the stock list by ID, while option **4** searches the tree. Enter **?** to redisplay the menu. Stock and history are held in memory for the current session.

## Source, report, and verification

- [Source files](Source_Code) define the structures (`Structures.h`), implement the operations (`Structures.cpp`), and dispatch console commands (`main.cpp`).
- [Test inputs and transcripts](Tests) cover the inspection workflow, validation, pending edits, tree deletion, and queue cancellation. The runner checks output in order and covers interrupted input. [Latest results](Tests/results.txt)
- [Execution screenshots](Screenshots) include current terminal output for cases 01–04, an interactive inspection, and the test summary.
- [Project report (PDF)](Report/CS212_Food_Expiration_Inspection_System_Report.pdf)
- [Arabic code walkthrough](Report/CS212_Code_Walkthrough_AR.pdf)
