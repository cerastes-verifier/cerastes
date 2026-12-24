"""Record 0076 as Part B1's commit has it (audit B1's points)."""
from pg import edit
edit('internal/decisions/0076-function-pointers.md', [(
"it is read over item 17's copy of the statement, taken where the `check` stands.",
"it is read over item 17's copy, one for each getter, taken before the whole `check`: a guard in the `check` does not protect the read, so `CERASTES_CHECK(k == 0 || g(x) == 1)` where `x` has no live list for `k == 0` is a false `lifetime` or `uninitialized` (Audit B1; fail closed, pinned; M8)."),
("a predicate loop that leaves such a cell in the" if False else "A predicate loop that leaves such a cell in the frame and has a `goto` to a label outside\n      it is refused (M8):",
 "A predicate loop that leaves such a cell in the frame (a cell declared after the loop counts where the `goto` leaves its block, one declared before it always) and has a `goto` to a label outside\n      it is refused (M8):")])

edit('internal/encoding.md', [(
"an outward `goto` beside a cell left in the frame; each `unsupported_statement` at the loop's keyword.",
"an outward `goto` beside a cell left in the frame (`declared_around`: a cell declared before the loop in an enclosing block always, one declared after it where the `goto` leaves its block, since a block's cells live to its closing brace); each `unsupported_statement` at the loop's keyword.")])
