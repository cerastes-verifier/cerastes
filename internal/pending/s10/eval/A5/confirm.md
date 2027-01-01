# Confirmation of area A5 (where the joined rows meet), S10 session 1

Auditor: Opus. Frozen build `build/s10/frozen/eval/` (16b59a7724), share `confirm5`, both modes unless said. D = `build/s10/confirm/A5/`.
**No wrong program verified: no unsound finding.** 81 programs of my own (over the forty asked for: 50 for part 1, 31 for parts 2 to 4; 26 of the 81 ran again
after a correction, because they were wrong as written or refused), two small sweeps (16 variants that count), 182 tests compared with and without the strict flags, 30 full strict runs.
No run was "not measured".

## 1. What was not run
### Strict flags (H15): held
- `D/strictcmp.py`: the kept Viper without a flag against the one with `--strict-init`, `--strict-owner` and both, bytes compared (C23 for a `.c`).
  102 tests whose header names a flag (`D/sc1.txt`) and 80 must-fail tests whose header names none (`D/sc2.txt`), 546 comparisons:
  **234 accepted, all 234 byte for byte the same, position maps too; 312 refused; none accepted that is refused without the flag.** This is the page's own sentence
  (`verifying.adoc` 980: "has the same Viper").
- Ten must-fail tests to the end, without a flag and with each flag alone (`D/strict10.out`, 30 runs, C23): same category and same lines.
- Not run: the comparison in C++20 for `.c` files; files with other options.

### List loops that remove and insert (H11, H27): held
| Program (`D/L/`) | Verdict, both modes | Run |
|---|---|---|
| l1t reverse, with the written list measure | verified | clean |
| l1w reverse that loses the reversed part | `leak` | leaks |
| l2t filter (free or push on `out`) | verified | clean |
| l2a removed node lost; l2b freed and still linked; l2c kept node walked again | `leak`; `permission`; `permission` | witness; witness; does not end |
| l3t insert behind the cursor of a K1 walk | verified | clean |
| l3a insertion drops the tail; l3b ties a cycle | `leak`; `permission` | witness both |
| l4t remove behind the cursor | verified | clean |
| l4a removed node lost; l4b freed, still linked; l4c tail lost | `leak`; `lifetime`, `invalid-free`, `permission`; `leak` | witness; witness; clean (my list had no tail there) |
| l5t, l5a, l5b the filter over a user's predicate: right, node lost, `out` dropped | verified; `leak`; `leak` | clean; witness; witness |
| l6t, l6a insert behind a K2 walk: right, tail dropped | verified; `leak` | clean; witness |
| l6u, l6b remove behind a K2 walk: right, node lost | verified; `leak` | clean; witness |

### H01 (a fold of the cursor's node before the walk moves): held, now run
- `h1a` `x = n->next; FOLD(nodes(n)); n = x`: `lifetime` at the use of `x`, `permission` at the brace. The step is never reached: the next node went into the fold.
- `h1b` the only form that meets the vacuous link row (fold on the last node alone): `leak` twice at the brace, the second "the node this iteration passed
  cannot be closed". That is the evaluator's argument, now seen. The program is right, so this is fail closed.
- `h1c` fold, then unfold again: verified, clean.

### `cerastes_forall` under a guard: held (each false one `postcondition`, or `invariant-preserved` for f2; each run a division by zero; each twin verified)
`f1or` (`c == 0 || forall`) and `f1left` (`forall || c == 0`) beside `owns_block` in an `ensures` (`D/F2/`); `f2` (`c > 0 ? forall : true`) beside `owns_block` in an invariant
(`D/K3/`); `f4` beside an ordering of two pointers (`D/F/`), `f6` with the ordering as the guard (`D/M/`); `f5` beside a `const` member (`D/F/`).

### S20's sparing beside lends and callbacks (H20): held
Each false claim is `division-by-zero` and UBSan reports it. Second path: a pointer local (`k1w`), a read lend with a write under a condition (`k3w`), a range lend (`k4w`), a callback with
an alias (`k5w`), a holder's member (`k6w`, `D/K3/`), a global that the callee's contract names (`k7w`), a callback with a holder (`k8w`, `D/K4/`), a call in the loop's condition (`k9w`).
The only twin that verifies by itself is `k9t`: in the six other forms with a twin cerastes forgets the spared fact as well (record 0085 item 5: loads and pointer variables stay unknown).
With the fact written into the invariant, k1t, k4t, k5t, k6t, k7t and k8t verify (`D/K4/`).

## 2. The ten lines
| Line | Does its program test it? | What I added | Verdict |
|---|---|---|---|
| H02 | weak (own word) | clause over a getter on a predicate without a value clause: v02t verified; v02w (one node not written) and v10w (a callee may change it) `invariant-preserved`, both with a witness | held |
| H04 | no twin; its `main` passes an empty tree | v04t verified; v04b clears `right`, v04a makes two owners of `left`: `leak`, `permission`, with a witness | held |
| H06 | yes, but no twin that verifies | v06t (no `return`) verified; `return` out of an ordinary loop inside a walk: v06ct verified, v06cw (share kept) `permission`, `leak` | held |
| H08 | **no**: `a2_k1_keep_fnptr.c` and its right twin `a2_k1_back_fnptr.c` fail with the same two errors (the node is not open), and `p9` is refused | K1: v08k1t verified, v08k1w `leak`; K2: v08t verified, v08w `leak` | held, by my pairs only |
| H10 | yes (a4, a5, a6, p5b with twins); `a1_k1_keep_value.c` has H08's weakness and shows nothing | v10w above | held |
| H12 | yes, but it has two faults at once and no twin | v12t verified; v12w (`break` after the tail was freed, no fold) `permission`, witness | held |
| H13 | yes, no twin, direct call only | in a nest and through a function pointer: v13t verified, v13w `permission` | held |
| H16 | yes | enumerators against a negative `int`, a conditional with an enumerator: right in both modes; an enumeration variable against an `int` is refused | held |
| H17 | yes | the last cell through a callee: `permission` for an array of 20, `long`, `unsigned char`; a `const` global refused; a non-`const` copy verifies, rightly | held |
| H25 | c2, c4, c5 yes; c1 and c3 are refusals | the value from before the loop freed after it: v25t verified, v25w `permission`, witness | held |

## 3. Fail closed
1. **`&n->value` as the first use of the cursor.** The walk is right (the evaluator's file as a whole is not: its hidden body keeps the pointer). Clean form `D/V/g1_addr_first.c`:
   `null-dereference`, `permission`; `g2` with a read of `n->value` before it verifies. **On record:** `memory.adoc` 3771 to 3783 names `&n->value` with `null-dereference` under "Reported although correct";
   `internal/notes/s9.md` 430 has the form in a condition. **Not** in record 0077's "Not built", `m8.md`, `s14.md` or the page's section on walks. The page's remedy "write the `unfold`" does not work in a
   K1 walk: `D/M/g3_addr_unfold_first.c` is `leak` and `permission` (a written unfold makes it no kept walk). The remedy there is a read first, or a local.
2. **The in-place reversal.** The evaluator's line is wrong: it CAN be written. `missing_decreases` asks for the measure, and with
   `CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))` the program verifies in both modes (`l1t`) and the wrong one is `leak` (`l1w`). On record: 0071 item 10, `annotations.adoc` 1274,
   `memory.adoc` 3645, and two tests (`own_block_site_reverse.c`, `own_list_loop_two_instances_written.c`). To correct: ledger H11, H27 and the fail-closed list, `state.md`, `handback.md`.

## 4. New, none of them unsound
1. **Status 3 (fail closed), a second trigger of bug 0006.** `D/M/m9_member_loop.c` (right, its runs are clean; `b` and `struct H h = {&b, 0}`, a loop that calls `poke(&h)` whose contract owns `*h` and `*h->p`, and no invariant
   about `h.p`): status 3 in both modes, "insufficient permission to access .. d_int". With `h.p == &b` in the invariant it verifies (`m10`). With `int** h` instead of the structure the user gets the right `permission` (`m7`, `m8`).
   No disjunction and no second local is needed, so 0006's summary is too narrow. Cause not traced.
2. **Wrong message (minor).** `D/M/m1_fntype_repointed.c`, `m3`, `m4`: the contract of a function type or of a function without a body ends with `h->p == cerastes_old(h->p)`, and the error says "write `h->p == cerastes_old(h->p)`". It must stand BEFORE
   `cerastes_owns(*h->p)` (`m5` verifies): the row is checked under the earlier conjuncts only (`src/vir/lower.cpp`, near 15802 and 15843). Neither the message nor `memory.adoc` 152 to 156 says so.
3. **Lint refuses a right text** (candidate by the plan's rule, no unsound one). `D/V/v02t_zero.c` in C++20: a clause whose whole condition is a `bool` getter, `CERASTES_KEEPS(zero(n), cerastes_whole(zero(n)))`. The encoder writes the bare call
   `.. && pgw_zero__4(v)`, and `_kept_parse_wand` (`scripts/lint_viper.py` 37161) takes only a parenthesised group, `true`, `false` or a ghost. The wand is record 0077 item 2's; the two false twins are `invariant-preserved` in the same mode. I did
   not find it in `s9.md`. With an `int` getter and `== 1` the lint is clean.

## 5. Not checked
`--msan`; the long tier; Silicon's reports (H18, H19); an ordering inside a `CERASTES_KEEPS` clause or an invariant; a K2 walk with `continue`; strict flags in C++20 over `.c` files.
