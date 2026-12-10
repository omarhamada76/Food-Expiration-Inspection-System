"""Run console regression tests against the compiled application."""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = {
    "06_tree": ["ID preorder:\n#60", "#25", "#80", "#65", "Removed #25", "Removed #80",
                "ID inorder:\n#60", "#65", "Added #50", "Latest removal: #80",
                "#50 | New", "Stock: 3 | Queue: 0 | Removal history: 3",
                "CS212 | Food Expiration Inspection System", "Goodbye."],
    "07_queue": ["Removed #2", "Inspection: #1 passed", "Next for inspection: #3",
                 "Removed #3", "Queued #1", "Next for inspection: #1",
                 "Stock: 1 | Queue: 1 | Removal history: 2", "Goodbye."],
    "05_pending": [
        "Next for inspection: #9 | Fresh eggs | qty 12 | expiry 2027-04-01 | Pending",
        "Stock by expiry (insertion sort):\n#3 | Bread", "#9 | Fresh eggs",
        "Inspection: #9 passed", "Next for inspection: #3", "Removed #9",
        "#3 | Bread | qty 1 | expiry 2027-04-01 | Pending",
        "Stock: 1 | Queue: 1 | Removal history: 1", "Goodbye.",
    ],
    "01_inspection": [
        "Next for inspection: #40", "Inspection: expired.",
        "Removed #40", "Batch not found.", "Inspection: #20 passed",
        "#20 | Rice | qty 30 | expiry 2026-12-07 | Passed",
        "Latest removal: #40", "Removal acknowledged.",
        "Stock: 1 | Queue: 0 | Removal history: 0", "Goodbye.",
    ],
    "02_sort_and_index": [
        "ID inorder:\n#20", "ID preorder:\n#40", "Updated #20.",
        "#20 | Brown rice | qty 26", "Stock by expiry (insertion sort):\n#60",
        "#20 | Brown rice", "#40 | Yogurt", "Removed #40",
        "ID inorder:\n#20", "#60 | Milk", "ID preorder:\n#60",
        "Stock: 2 | Queue: 0 | Removal history: 1", "Goodbye.",
    ],
    "03_validation": [
        "Invalid menu choice.", "Invalid menu choice.", "Stock is empty.",
        "Inspection queue is empty.", "Removal history is empty.",
        "Removal history is empty.", "Batch not found.", "Enter a positive whole number.",
        "Food name is required.", "Enter a positive whole number.", "Enter a valid date",
        "Enter a valid date", "Added #7.", "Duplicate batch ID.", "Queued #7.",
        "Batch already queued.", "Next for inspection: #7", "Removed #7",
        "Inspection queue is empty.", "Stock: 0 | Queue: 0 | Removal history: 1", "Goodbye.",
    ],
    "04_history_and_queue": [
        "Queued #10.", "Queued #20.", "Removed #20", "Next for inspection: #10",
        "Removed #10", "Inspection queue is empty.", "Latest removal: #10",
        "Removal acknowledged.", "Latest removal: #20", "Removal acknowledged.",
        "Removal history is empty.", "Stock: 0 | Queue: 0 | Removal history: 0", "Goodbye.",
    ],
}


def run(binary, script):
    result = subprocess.run([str(binary)], input=script, capture_output=True,
                            text=True, check=True, timeout=10)
    return result.stdout


def main():
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "build/food_inspection").resolve()
    for name, expected in sorted(CASES.items()):
        output = run(binary, (ROOT / f"{name}.in").read_text())
        cursor = 0
        for phrase in expected:
            position = output.find(phrase, cursor)
            if position == -1:
                raise AssertionError(f"{name}: missing ordered result {phrase!r}\n{output}")
            cursor = position + len(phrase)
        (ROOT / f"{name}.out.txt").write_text(output)
        print(f"PASS {name} ({len(expected)} ordered output checks)")
    assert "Input closed. Goodbye." in run(binary, "1\n99\nInterrupted\n")
    print("PASS end_of_input (interrupted add exits safely)")


if __name__ == "__main__":
    main()
