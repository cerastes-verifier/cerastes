"""Record 0076 item 19 as Part S2's commit has it (points found while building)."""
from pg import edit
edit('internal/decisions/0076-function-pointers.md', [(
"**a block site whose root is neither a parameter nor a file-scope global**", "**a block site whose root is neither a parameter nor a global**"),
("an operand of a pointer comparison or difference, an argument of a `pure` function whose result is a scalar and no pointer.",
 "an operand of a pointer comparison or difference, or a pointer used as a condition (`if (p)`, which compares it with null), a value that is discarded (`(void)p;`, the left of a comma), an argument of a `pure` function whose result is a scalar and no pointer.")])
