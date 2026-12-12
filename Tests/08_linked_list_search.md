# Linked List search test

The [test input](08_linked_list_search.in) runs each check in one fresh program session. The test first searches an empty list and then adds batches 40, 20 and 60 in that order. The [test runner](run_tests.py) checks the expected responses in order, including every field in both stock listings.

| Input | Expected output | Actual output | Result |
| --- | --- | --- | --- |
| Option 15 on startup | Empty-list message and return to the menu | `Linked List is empty. No batches to search.` | Pass |
| Option 15, ID 20 | Return the middle record | `ID: 20 \| Name: Rice \| Quantity: 5 \| Expiry: 20261207` | Pass |
| Option 15, ID 99 | Report the missing ID | `Batch not found in the Linked List.` | Pass |
| Option 15, ID 40 | Return the first record | `ID: 40 \| Name: Yogurt \| Quantity: 12 \| Expiry: 20261206` | Pass |
| Option 15, ID 60 | Return the last record | `ID: 60 \| Name: Milk \| Quantity: 9 \| Expiry: 20261208` | Pass |
| Option 15, ID 0 | Reject an invalid ID | `Invalid ID. Enter a positive number.` | Pass |
| Option 2 before and after the searches, then option 13 | Identical stock fields and order, 3 active batches | Both listings show 40, 20, 60 with identical fields. Counts were 3 active, 0 queued, and 0 removed. | Pass |

[Full console output](08_linked_list_search.out.txt) · [Suite results](results.txt)
