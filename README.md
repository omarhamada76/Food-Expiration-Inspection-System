# Food Expiration Inspection System

CS212 Data Structures · Project 150

A console application for recording food batches, checking their expiry dates, and reviewing recent removals.

The project implements its own stack, FIFO queue, linked list, binary search tree, and insertion sort. It uses the C++ standard headers `<iostream>`, `<string>`, and `<sstream>`.

## Compile and run

Open the project folder in VS Code and run the commands below in its terminal. Use a C++17 compiler.

**macOS / Linux**

```sh
mkdir -p build
c++ -std=c++17 Source_Code/Structures.cpp Source_Code/main.cpp -o build/food_inspection
./build/food_inspection
```

**Windows (PowerShell with MinGW g++)**

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 Source_Code/Structures.cpp Source_Code/main.cpp -o build/food_inspection.exe
.\build\food_inspection.exe
```

Choose 1 to add a batch, 6 to queue it, and 8 to inspect it. Dates use `YYYY-MM-DD`. Choose 0 to exit.

## Tests and report

- [Test inputs and sample output](Tests)
- [VS Code screenshots](Screenshots)
- [Project report](Report/CS212_Food_Expiration_Inspection_System_Report.pdf)
- [Arabic code walkthrough](Report/CS212_Code_Walkthrough_AR.pdf)
