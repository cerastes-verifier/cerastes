# Part R, src/vir/check.cpp and src/vir/lower.cpp: every text that named M4.5f2 (16 hits in check.cpp, 1 in lower.cpp)

Line numbers are those of the file after the edit (clang-format moved one string, check.cpp:1270, onto two lines). Classified by the branch each text belongs to (read in the source), against the plan's §1 "Not built" list and
Flip F4, and against build/m4.5f2/s1/partR-encode.md. Strings and comments only: no branch, tag, category or position changed. `scripts/format.sh --check`: 106 files conform. Build:
`flock build/m4.5f2/build.lock cmake --build build/cmake` clean. `build/cerastes-vir-selftest <dir>`: 4197 lowering cases, 827 rejection cases checked, 0 problems (I ran it: it is no proof run). Every `must_contain` of the
self-test (`src/viper/selftest_cases33/48/49.inc`: "does not have exactly one parameter", "that is not a statement of its own", "is neither a constant nor an unmarked variable", "applies itself in its `requires` or `ensures`",
"outside the `requires` and `ensures` of a function with a body", "a read in the value of the getter", "which holds a loop") is a prefix before the "(record ...)" parenthetical; no case needs an edit. Nothing in tests/,
doc/ or scripts/ quotes a changed text (the grep of the self-test and of `tests/` for the changed fragments found none).

## Changed (STAYS: the form the branch refuses is not built; new home)
| line | form refused by the branch | old -> new home |
|---|---|---|
| 500 (comment) | an `owning` member that closes a cycle of ownership (0055 item 2; the message beside it names no home) | M4.5f2 -> M4.5f4 |
| 1270 | a predicate with other than one parameter: several (a value parameter or a second pointer parameter) or none | M4.5f2 -> M4.5f3 for several, and "no parameter at all is M8" added (the branch also takes none; encode.cpp:8274 says the same) |
| 1571 | a call of an instance-holding function that is not a statement of its own (inside an expression) | M4.5f2 -> M8 |
| 1587 | an argument of such a call that is neither a constant nor an unmarked variable (a loaded pointer, an offset) | M4.5f2 -> M8 |
| 1663, 1668 | an atom (or a block atom) beside an instance in one contract (the liveness cell would be held twice) | M4.5f2 -> M8 |
| 7338 | an atom in a `pure` function's `requires` that is not `reads(*p)` or `reads_range(p, n)` on a parameter, a place reached through a loaded pointer included (0062 item 3) | M4.5f2 -> M8 (reworded: "a place reached through a loaded pointer included") |
| 7412 | a `pure` function that applies itself in its `requires` or `ensures` (0062 item 10) | M4.5f2 -> M8 |
| 7447 | `pure` functions that apply each other in a cycle (0062 item 10) | M4.5f2 -> M8 |
| lower.cpp:30964 (comment) | a getter reaching an expression lowering of a position that refuses it | "a `check`, a loop invariant and a measure are M4.5f2's" -> "a `check` is M8's; a loop invariant and a measure are M4.5f2's (record 0070 items 10 and 12), lowered by the commits that lift them" |

## Left as they are (listed; the commit that lifts the form changes them)
LIFTED (the branch refuses only a form this plan builds):
- 1629 `fold_loop_rule`: a `fold` or an `unfold` in a function that holds a loop (item 11, Commit 4).

MIXED (one branch refuses a lifted and a staying form; the text stays; "split in" is the commit that touches the rule, as in partR-encode.md):
| line | branch | lifted part | staying part (home) | split in |
|---|---|---|---|---|
| 1278 | the predicate's parameter is not a pointer to a bool, an integer, an enumeration or a structure of those | a structure with a pointer member that is a link (a pointer to a structure) | a pointer member that is no link, an array or structure member (M8); a value parameter (M4.5f3, not named by the text) | Commit 1a |
| 1295 | the predicate's body is not `cerastes_owns_block(p)` | a condition (the guard), a nested instance and a value clause (items 1, 3) | another atom, `?:` or any other condition, a value clause that reads a member or computes (M8) | Commit 1a |
| 1401 | an instance outside a top-level `&&` conjunct of a contract (`instance_ok_`) | in a loop invariant (item 10), and the nested instance of a body | under `!`, `||`, `?:` or a guard, in a `check`, a measure, code, a bodiless contract (M8) | Commit 1a / 4 |
| 1449 | a read in a getter's value that is not a member of the unfolded object | a link read as the nested application's argument (item 8) | any other loaded read (M8) | Commit 2 |
| 7086 (comment), 7092 | a getter applied outside the `requires` and `ensures` of a function with a body | in a loop invariant (item 10), in a getter's value and in a measure (items 8, 12) | in a `check`, in a function with no body (M8) | Commit 2 / 4 |

Not touched on purpose: `M4.5f3` texts about array values (check.cpp:1787, 1827, 5846, 5977, 6003, 6166), "M4.5f1 Part A/B" comments (1223, 1437, 5513, lower.cpp:9515, 15075, 15078) and "M4.5e1e2" (history, not
homes of a form this plan decides). pins.md's check.cpp list agrees line for line (500, 1270, 1571, 1587, 1663, 1668, 7338, 7412, 7447 stay and are re-homed here; 1278, 1295, 1401, 1449, 7086, 7092 mixed;
1629 lifted); where pins.md says 1270 STAYS and 500 STAYS without a home, §1 supplies M4.5f3 (a value parameter or a second pointer parameter) and M4.5f4 (recursive `owning`).
