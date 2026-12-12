"""Run console regression tests against the compiled application."""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = {'01_inspection': ['Batches awaiting inspection (front to rear):\nID: 40',
                   'ID: 20',
                   'Inspecting batch:\nID: 40',
                   'Batch is expired.',
                   'Batch not found.',
                   'Inspecting batch:\nID: 20',
                   'Batch is not expired.',
                   'Removed batches (last removed first):\nID: 40',
                   'Last removed batch was restored',
                   'ID: 40 | Name: Yogurt',
                   'Batches in stock: 2\nBatches awaiting inspection: 0\nRemoved batches: 0',
                   'Exiting program...'],
 '02_sort_and_index': ['Batch updated successfully.',
                       'Batches sorted by expiry date (earliest first):\n'
                       'ID: 20 | Name: BrownRice | Quantity: 26 | Expiry: 20261206\n'
                       'ID: 60 | Name: Milk',
                       'ID: 40',
                       'Stock batches:\nID: 40',
                       'Inorder: 20 40 60 \nPreorder: 40 20 60 ',
                       'Batch deleted successfully.',
                       'Inorder: 20 60 \nPreorder: 60 20 ',
                       'Exiting program...'],
 '03_validation': ['Invalid Choice!',
                   'Invalid Choice!',
                   'No batches in stock.',
                   'No batches awaiting inspection.',
                   'No removed batches.',
                   'No removed batches to restore.',
                   'Batch not found.',
                   'Invalid ID.',
                   'Invalid quantity.',
                   'Invalid date.',
                   'Batch added successfully.',
                   'Duplicate ID.',
                   'Batch added to the inspection queue.',
                   'Batch is already awaiting inspection.',
                   'Invalid date.',
                   'Batches in stock: 1\nBatches awaiting inspection: 1\nRemoved batches: 0',
                   'Exiting program...'],
 '04_history_and_queue': ['Batch is expired.',
                          'Batch is expired.',
                          'Removed batches (last removed first):\n'
                          'ID: 20 | Name: Milk | Quantity: 5 | Expiry: 20261206\n'
                          'ID: 10',
                          'Cannot restore. A batch with ID 20 already exists',
                          'Batch deleted successfully.',
                          'Last removed batch was restored',
                          'Last removed batch was restored',
                          'No removed batches.',
                          'Exiting program...'],
 '05_pending': ['Batch is awaiting inspection. Cannot delete it now.',
                'Batch updated successfully.',
                'Batches awaiting inspection (front to rear):\n'
                'ID: 9 | Name: FreshEggs | Quantity: 12 | Expiry: 20270401',
                'Batch is not expired.',
                'Batch deleted successfully.',
                'No removed batches.',
                'Batches in stock: 0\nBatches awaiting inspection: 0\nRemoved batches: 0',
                'Exiting program...'],
 '06_tree': ['Inorder: 25 27 60 65 80 90 \nPreorder: 60 25 27 80 65 90 ',
             'Batch deleted successfully.',
             'Batch deleted successfully.',
             'Batch deleted successfully.',
             'Inorder: 27 60 65 \nPreorder: 60 27 65 ',
             'ID: 65 | Name: Food',
             'Batch not found.',
             'Batches in stock: 3',
             'Exiting program...'],
 '07_queue': ['Inspection queue is full.',
              'Inspecting batch:\nID: 1 |',
              'Batch is not expired.',
              'Batch added to the inspection queue.',
              'Batches awaiting inspection (front to rear):\nID: 2 |',
              'ID: 11 |',
              'Batches in stock: 11\nBatches awaiting inspection: 10\nRemoved batches: 0',
              'Exiting program...']}


# Both stock listings must match every field and the original list order.
STOCK = (
    "Stock batches:\n"
    "ID: 40 | Name: Yogurt | Quantity: 12 | Expiry: 20261206\n"
    "ID: 20 | Name: Rice | Quantity: 5 | Expiry: 20261207\n"
    "ID: 60 | Name: Milk | Quantity: 9 | Expiry: 20261208\n"
    "\n===== Food Expiration Inspection System ====="
)
LIST_PROMPT = "Enter your choice: Enter batch ID to search in the Linked List: "
CASES["08_linked_list_search"] = [
    "15. Search a batch by ID (Linked List)",
    "Enter your choice: Linked List is empty. No batches to search.",
    STOCK,
    LIST_PROMPT + "ID: 20 | Name: Rice | Quantity: 5 | Expiry: 20261207",
    LIST_PROMPT + "Batch not found in the Linked List.",
    LIST_PROMPT + "ID: 40 | Name: Yogurt | Quantity: 12 | Expiry: 20261206",
    LIST_PROMPT + "ID: 60 | Name: Milk | Quantity: 9 | Expiry: 20261208",
    LIST_PROMPT + "Invalid ID. Enter a positive number.",
    STOCK,
    "Batches in stock: 3\nBatches awaiting inspection: 0\nRemoved batches: 0",
    "Exiting program...",
]


def main():
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "build/food_inspection").resolve()
    for name, expected in CASES.items():
        script = (ROOT / f"{name}.in").read_text()
        result = subprocess.run([str(binary)], input=script, capture_output=True,
                                text=True, check=True, timeout=10)
        cursor = 0
        for phrase in expected:
            position = result.stdout.find(phrase, cursor)
            if position == -1:
                raise AssertionError(f"{name}: missing ordered result {phrase!r}\n{result.stdout}")
            cursor = position + len(phrase)
        (ROOT / f"{name}.out.txt").write_text(result.stdout)
        print(f"PASS {name} ({len(expected)} ordered output checks)")


if __name__ == "__main__":
    main()
