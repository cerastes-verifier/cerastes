# mutator-fin report 2: the mutation lane over Part F1a's must-fail tests (commit 4bec32d516)

M = `S/mutator-fin/`. `scripts/viper_mutate.py`, rows `expected` (the check rows at the C lines a test expects), all classes, c23 only,
Viper from W's build (`M/mvpr`, no-prover hook), `--jobs 3` through `memrun`. Time box 75 min (18:02 to 19:15Z), load 13 to 65.
Results per mutant: `M/mut/*.jsonl`; `M/mut/classes.txt` (row kinds), `M/mut/owed.md` (the tool's own list), `M/classify.py`, `newness.py`, `where.py`.
No file of the tree was changed.

## Done, in the briefing's order (all must-fail; `forall_struct_` omitted)
| file | mutants | survivors | killed | invalid |
|---|---|---|---|---|
| leaf_apart_shared | 24 | 21 | 3 | 0 |
| facts_wrong | 88 | 77 | 11 | 0 |
| two_leaves_value | 61 | 24 | 37 | 0 |
| member_wrong | 254 | 134 | 120 | 0 |
| types_unframed | 24 | 20 | 4 | 0 |
| sites_wrong | 93 | 81 | 12 | 0 |
| old_other_leaf | 80 | 43 | 37 | 0 |
| unindexed_wrong (CUT: 56 of 228) | 56 | 18 | 36 | 2 (300 s timeouts, line 87, conjunct-dropped) |
| total | 680 | 418 | 260 | 2 |

**Not run:** the other 172 mutants of unindexed_wrong; leaf_kinds_value (74), namespace_wrong (108, C++ only), neighbours_past (12),
nested_member (87), post_read_false_alarm (12), two_leaves_caller (250), unindexed_sibling_wrong (136). No C++20 pass.

## The 418 survivors
| what | count | verdict |
|---|---|---|
| `guard-true` (every one) | 46 | equivalent: `G ==> C` made `true ==> C` is a stronger row; only a must-verify could see it |
| `bound-widened`, the widened comparison in a premise | 128 | equivalent: a stronger row |
| `bound-widened`, in a consequent | 15 | equivalent: the clause's domain (stronger), a passing row's typing range, or a conjunct that is not the fault |
| `assert-/conjunct-/exhale-dropped`, `amount-raised` (229) | 229 | by the row, below |

Of the 260 "killed", 37 are a NEW error from a strengthened row (13 `guard-true`, 24 `bound-widened`): no row is exercised by those, and
they are not counted as another test's kill below (a kill there is a report lost, or the mutant verifying).

**Of the 229 (rows dropped or amounts raised), by the row:**
- **on a row whose shape is in the pre-part corpus: not this part's** (record 0067 item 10, M4.8's list), 202 of the 229. By count the
  largest: exit read-back "returns without the permission to read .. it borrowed", "address of an element may still be in use when its
  lifetime ends" (`member_wrong`), "calls .. without the permission to read it", its scope-exit `exhale`s, uninitialized, null rows.
- **new with the part, another test kills it (13):** framing rows of a member read under the binder ("in `x_pos`: the contract of .. reads
  `p[i].x` without owning it"), passing in their own file (`facts_wrong`, `leaf_apart_shared`, `member_wrong`, `old_other_leaf`,
  `types_unframed`): the same row kind is dropped-and-lost in `negative/forall_struct_sites_wrong.c` and `_types_unframed.c`.
- **new text, older kind of row, killed by no test of the run (7):** in `facts_wrong` and `leaf_apart_shared`: the `p + 1` null and
  forms-outside rows (2) and the argument's `n - 1` overflow rows (2) of `keep_head` (records 0061, 0065), and the framing row of an
  unindexed `p[1].x` in a `requires` (3, record 0064 item 7). Their shape is new only by the program around them; I traced no killer.
- **OWED, one twin (7):** the overflow row of a DIVISION over members under the binder ("dividing the smallest value of `int` by -1
  overflows"): every twin fails that division's zero-divisor row, none its other row, and no quantifier test (scalar ones included)
  expects this overflow. It closes with a clause `p[i].x / p[i].y >= 0` under preconditions that exclude `y == 0` and allow `y == -1` with
  `x` the smallest `int`: `overflow` at the quantifier. The same walker's addition overflow IS killed (`member_wrong`), so the mechanism
  has a carrier; the division form under a member read has none. Not added (tests are frozen).

## Limits of this reading
- "Killed elsewhere" is by class and row KIND (map category and message with names folded, quantified or not), not by identical row text: the
  tool's own grouping is by the whole row and lists 111 new unkilled groups (`owed.md`), most of them one row in one program and most
  of them `bound-widened`, equivalent as above.
- A survivor on a row that another file of the NOT-RUN set exercises may still be listed as owed or old; `neighbours_past` in particular
  is the off-by-one of the framing row and was not run.
- The driver was swapped once (18:26Z) for one that keeps each mutant's result as it completes (`mut_partial.py`, imports the tool
  unchanged); `two_leaves_value` was restarted then. No counsel call. No process of mine is left.
