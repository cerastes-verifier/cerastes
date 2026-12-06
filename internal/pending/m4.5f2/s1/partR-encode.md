# Part R, src/backend/encode.cpp: every text that named M4.5f2 (43 hits of `M4.5f2`; none of "q548" other than the two "question 548")

Line numbers are those of the file after the edit (the changes are one-line, apart from clang-format joining
`return fail(` and its string at 8375). Classified by the branch (the form it refuses), read in the source, against
the plan's §1 "Not built" list and "Lifted"; pins.md is the cross-check. Strings and comments only: no branch, tag,
category or position changed. `scripts/format.sh --check`: 106 files conform. Build: `flock build/m4.5f2/build.lock
cmake --build build/cmake` clean. No test, doc or script quotes any of these texts (grep of tests/, doc/, scripts/).

## Changed (STAYS: the form the branch refuses is not built; new home)
| line | form refused by the branch | old -> new home |
|---|---|---|
| 8049 | an atom beside an instance in one contract | M4.5f2 -> M8 |
| 8065 | an atom beside an instance in a getter's `requires` | M4.5f2 -> M8 |
| 8274 | a predicate with several parameters (a value parameter or a second pointer) | M4.5f2 (q548) -> M4.5f3 (q548 kept) |
| 8309 | a predicate whose parameter is not a pointer (a value parameter) | M4.5f2 (q548) -> M4.5f3 (q548 kept) |
| 8319 | a predicate's parameter that is a pointer to a pointer; the text "a list node or a nested object" named lifted forms and is dropped | M4.5f2 -> M8 |
| 8365 | a body that is a block of other than one statement; reworded to "not exactly one `return` statement (a declaration, a `static_assert` or a second statement)" (the old list named value clause and condition, which the branch cannot see) | M4.5f2 -> M8 |
| 8375 | no `return` as the body's statement (a `static_assert`, another statement); reworded likewise | M4.5f2 -> M8 |
| 8401 | a body that is a call other than `cerastes_owns_block(p)` (another function, or the block atom with other arguments); reworded | M4.5f2 -> M8 |
| 8405 | the block atom is not on the parameter (a block reached through a load or an offset) | M4.5f2 -> M8 |
| 8574 | an instance call with other than one argument (a predicate with further parameters) | M4.5f2 -> M4.5f3 |
| 8597 | an instance over something that is not a pointer parameter or the result (a loaded pointer, an offset) | M4.5f2 -> M8 |
| 8694 | a call of an instance-holding function that is not its own statement | M4.5f2 -> M8 |
| 8704 | an argument of such a call that is not a constant or an unmarked variable | M4.5f2 -> M8 |
| 9792 | the shape of a getter's `cerastes_unfolding(P(p), ...)` call node (not an instance, not one parameter, not held by the `requires`) | M4.5f2 -> M8 |
| 9894 | a getter body that is not one `return cerastes_unfolding(P(p), E);` | M4.5f2 -> M8 |
| 10257 | `cerastes_old_value` in a `pure` function | M4.5f2 -> M8 |
| 10261 | `cerastes_old_value` in a quantifier's function | M4.5f2 -> M8 |
| 10298 | `cerastes_old_value` of a call that is no getter's application (not `pure`, a predicate) | M4.5f2 -> M8 |
| 10308 | `cerastes_old_value` of a `pure` function that is no getter | M4.5f2 -> M8 |
| 10324 | `cerastes_old_value` of something that is neither a getter's application nor the direct form | M4.5f2 -> M8 |
| 10365 (comment), 10418, 10435 | a `pure` function reaching itself through its contract; mutual recursion among `pure` functions (0062 item 10) | M4.5f2 -> M8 |
| 24702 | `fold`/`unfold` with other than one argument (a predicate with further parameters) | M4.5f2 -> M4.5f3 |
| 32950, 32952 | an `owning` field that closes a cycle of ownership (0055 item 2) | M4.5f2 -> M4.5f4 |

## Left as they are (listed; the commit that lifts the form changes them)
LIFTED (the branch refuses only a form this plan builds):
- 8419 `reject_call_in_annotation`, an instance of a predicate in a loop invariant (item 10).
- 30061 `fold`/`unfold` in a function that holds a loop (item 11).

MIXED (one branch refuses a lifted and a staying form; each is split by the commit named; "first" is the first commit that touches the rule):
| line | branch | lifted part | staying part (home) | split in |
|---|---|---|---|---|
| 7983 | an `ensures` on a getter (any) | `ensures(r, C)`, C a conjunction of comparisons of `r` and constants (item 8) | any other `ensures` clause (M8) | Commit 2 |
| 8323 (comment), 8343 | a pointer member of the predicate's structure | a pointer to a structure (a link) | a pointer to anything else (M8) | Commit 1a |
| 8381 | a body whose return expression is not a call | the guard `p == NULL \|\| (B)` and a `land` chain of atom, nested instance, value clauses | `?:`, another condition, a value clause that reads a member or computes, a read of memory (M8) | Commit 1a |
| 8396 | a body whose whole expression is a call of a predicate | (none by itself: a nested instance is `Q(p->m)` under `&&`, never the whole body; the text names a nested or recursive instance, which is lifted) | an instance with no block atom of its own (M8): the form is not in B's grammar. Flagged: STAYS by the branch, left because its text names a lifted form; the 1a reader rewrites the branch | Commit 1a |
| 8423 | a predicate in a `decreases` (loop clause or any `decreases`) | a getter's measure `P(p)` and `g(a)` measures (items 8, 12) | an instance in a loop's `decreases`, in a non-getter function's `decreases` (M8) | Commit 2 / 4 |
| 9269 (`kLoadedReadMessage`) | a read through a pointer loaded from memory in a `pure` function | `g(p->m)`'s link, read only as the nested application's argument (item 8) | any other loaded read, a pointer leaf read as a value (M8) | Commit 2 |
| 9376 | an application in the value of a getter | a getter applied to the nested instance's argument, itself included | a function that is no getter, a getter anywhere but on the nested instance (M8) | Commit 2 |
| 9385 | an application in a `decreases` | `g(a)` alone as a component (item 12) | a getter application inside arithmetic, a `pure` function that is no getter (M8) | Commit 4 |
| 9421 | a getter application in the body or contract of a `pure` function | a getter applying a getter or itself (item 8) | a getter in a `pure` function's contract that is no nested application (M8) | Commit 2 |
| 9425 | a getter application outside a contract (`check`, loop invariant) | in a loop invariant (item 10) | in a `check` (M8) | Commit 4 |
| 9851 | a read in the value of `cerastes_unfolding` that is not a scalar leaf | a link read as the nested application's argument | a pointer leaf read as a value (M8) | Commit 2 |
| 10265 | `cerastes_old_value` in a `check`, a loop invariant or a `decreases` | in a loop invariant (item 9) | in a `check` or a `decreases` (M8) | Commit 4 |
| 24710 | `fold`/`unfold` over something that is not an unmarked variable | the null pointer constant as a `fold`'s argument (item 6) | a loaded pointer (M8), a marked pointer (M8), a null constant for `unfold` (M8) | Commit 1a |
| 24720 | `fold`/`unfold` over something that is not a local | the same null constant | the same (M8) | Commit 1a |

Dropped from pins.md's "stays" list for encode.cpp, by reading the branch: 9269 and 9376 (pins.md said LIFTED/partly; they are mixed as above), 24710/24720
(pins.md said STAYS for the loaded pointer; the branch also takes the lifted null `fold` argument). pins.md's 8049 to 8065, 8274 to 8319 and 10257 to 10435 rows agree.
