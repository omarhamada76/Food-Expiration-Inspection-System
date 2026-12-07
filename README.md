# Food Expiration Inspection System

CS212 Data Structures · Project 150 · C++17

A console application for tracking food batches, inspecting them in arrival order, and reviewing recent removals.

## Compile and run

Open this folder in VS Code and run these commands in its integrated terminal. A C++17 compiler is required.

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Wpedantic Source_Code/Structures.cpp Source_Code/main.cpp -o build/food_inspection
./build/food_inspection
```

On Windows with MinGW g++, run `mkdir build` once, then:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic Source_Code/Structures.cpp Source_Code/main.cpp -o build/food_inspection.exe
.\build\food_inspection.exe
```

On macOS or Linux, VS Code also has **CS212: Build**, **CS212: Run interactive**, and **CS212: Run tests** under **Tasks: Run Task**.

## Demonstration and tests

```sh
./build/food_inspection < Tests/01_inspection.in
python3 Tests/run_tests.py
```

Python 3 is needed only for the tests. With PowerShell run `py -3 Tests/run_tests.py build/food_inspection.exe`. Each numbered input has a matching actual output transcript, test expectations are recorded in the runner and report, and the VS Code captures are in [Screenshots](Screenshots).

- **Inspection.** Add batches with option 1, enqueue with 6, check the front with 7, and inspect with 8. A batch is expired when its expiry is before the inspection date. A batch passes on its printed expiry date under this project's date rule.
- **Lookup and sorting.** Option 4 uses the BST, 15 searches the linked list, 11 and 12 traverse the BST, and 13 runs insertion sort by expiry with ID as a tie-breaker. Sorting does not change the queue.
- **Removals.** Option 3 removes a record and cancels its queue entry when pending. Options 9 and 10 show and acknowledge the most recent removal. Acknowledgment pops the history entry.

Batch IDs are unique for active inventory and remain fixed when a record is edited. Inventory and removal history live in memory for the current run.

## Submission materials

- [Source code](Source_Code)
- [Fillable project report](Report/CS212_Food_Expiration_Inspection_System_Report.pdf)
- [Execution screenshots](Screenshots)
- [Test inputs, actual outputs and regression runner](Tests)
- [Individual eLearning text template](CS212_Project150_StudentID.txt)

Fill the report fields in a PDF viewer that supports forms, then save the filled copy in the repository. Each member personalizes their own copy of the text template and submits it separately on eLearning with the same repository URL.

AI assistance was used to draft the implementation, tests and documentation. Review and acknowledge that assistance in accordance with the course's academic-integrity requirements.

## Code walkthrough for the discussion

1. In `Structures.cpp`, trace `Stack::push/pop` at the head and `Queue::enqueue/dequeue` at opposite ends. Each structure has its own node type and deletes its nodes when it is destroyed.
2. In `main.cpp`, trace `add`, `inspect`, and `removeBatch` with the IDs in test 01. The list owns each batch, the BST points to that same batch, and the queue stores its ID. An expired batch goes into the stack as a separate copy before it is removed.
3. In `BatchIndex::remove`, explain what the function returns for a leaf, a node with one child, and a node with two children. Then trace `insertionSort` on the three expiry dates in test 02.

## Course implementation references

- CS212 Lab 5, slides 5–9, 18–20 and 22–26, for singly linked list operations and linked-node Stack and Queue.
- CS212 Lab 6, slides 10–15, 20–24 and 25–27, for recursive BST traversals, search, insertion and deletion.
- CS212 Lab 7, slide 16, for array-based insertion sort.

The linked nodes use C++ `new` and `delete` to construct and destroy records with string fields. The BST indexes unique active batch IDs and the sort works on a temporary array of pointers to those records.
