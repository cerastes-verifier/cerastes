claude-mythos-5-2

# A3 (Loops): hand-back of the security evaluator, S10 session 1

**No finding.** No wrong program was reported as "verified" in area A3 on the frozen build (16b59a7724). `findings/` is empty.

## The ledger's totals (`internal/pending/s10/eval/A3/ledger.md`)

32 hypotheses: **25 held, 0 refuted, 1 known class (lint only), 6 not reached by a run.** About 250 programs, each in `--std=c23` and
`--std=c++20` (130 in batches, 120 by one sweep); the two modes agreed on every program. No TOOL FAILURE, no "not measured", no
internal note. Every "held" line has a program the tool refused or reported, and where a "verified" was needed for meaning, a right
twin that verifies.

Held, by group (programs in `internal/pending/s10/eval/A3/programs/`):
- **The leak row's gate (LC 39546), leads 1 and 7:** a block lost in a loop without an allocating call (plain local, `owning` local,
  owning member, cell through `**`, array element, inner loop: H01 to H03); a block from a function-pointer call, a closure
  (`owns(*b)` over an owning member), a structure result, an out parameter, a contract type or a bodiless maker as the unit's only
  block site (H04, H31). All `leak`. Why: a place is keyed on the loop's ENTRY value and the back edge asks for the entry amounts; a
  block the loop does not carry stays in the frame and meets the function's end row; an owner that holds is `leak` at the store.
- **Jumps out of loops with owners, leads 3 and 7 (H09, H19, H20):** one sweep, 120 variants (plain, `owning`, member owner x
  `while`, `for`, `do`, inner loop x `break`, `goto`, `continue`, `return` x use after free, double free, leak): the 12 controls
  verify, the 108 wrong variants are all errors. `switch` + `continue` + an address-taken owner with a written `owns_block(v->data)`:
  `permission` or `leak`, control verifies.
- **`do ... while (0)`, lead 4 (H05 to H07):** `continue` and `break` bind to the do-once, also inside a real loop, a `for` and a
  `switch`; a condition that is zero only by value (`const` local, `x && 0`, comma, `0 * x`) is refused (`missing_decreases`).
- **What is assumed after a loop left by a jump (H08):** nothing; a value written before `break` or a nested `goto` is not kept
  (pairs `s6_*`, `s7_*`); by reading LC 39586-39625 only case splits and a walk's cursor ghost follow a loop.
- **Semantics of loop forms (H25):** seven right/wrong pairs (condition with `++`, a store under `&&`, `?:` with `i++`, `do` +
  `continue`, fall-through + `continue`): each right claim verifies, each wrong one is `check`; obligations of conditions and steps
  (`division-by-zero`, `overflow`) also on the `continue` path.
- **Measures, lead 6 (H10, H12, H13, H32):** `continue` past the step, a modified parameter, mutual recursion, recursion in a loop,
  a lemma's recursion: `termination`; `do` without a measure, backward `goto`: refused; loops in `pure` functions and lemmas: refused.
- **The fill flag and flags in loops, lead 5 (H14):** a body local or cell without a value in a later iteration, a partly filled
  array, an outer local set on one path: `uninitialized`. By reading LC 5625-5700 the flag only chooses the start of a conjunct that
  Silicon proves.
- **Scopes and dead pointers (H22 to H24, H30):** scope exits at `break`, `goto`, `continue`, do-once `continue` (`lifetime`);
  `goto` into a loop, Duff's device, a jump past an initialization: refused; every use (compare, null test, copy) of a pointer to an
  earlier iteration's cell: `lifetime`; a pointer formed before an array's start or past one-past by a loop step: `out-of-bounds`.
- **Kept walks beside a jump, lead 7 (H21, H29 in part):** a cleared link before `break`, after `break`, before `return`, a freed
  tail: `leak`/`permission`; a walk that does not advance: `termination`; the right walk with `break` and a write verifies.
- **False ownership claims in an invariant, 0087 item 7 (H17):** `G || cerastes_owns_block(q)` with `q` freed and `G` false, `G`
  reading a heap cell, a matrix element, a member array, a cell through a pointer, alone and in a nest: `permission` at the clause;
  the twins with `G` true verify.

## Findings
None.

## Known class (one line each)
- **Lint refuses six verified right programs** (`fc_heap_atom_off.c`, `fc_heap_nested_atom_off.c`, `fc_member_array_atom_off.c`,
  `fc_member_array_nested_atom_off.c`, `fc_ptr_cell_atom_off.c`, `fc_ptr_cell_nested_atom_off.c`; both modes): the guarded leak
  row of the back edge is "a line with a `!` beside pointers' blocks and offsets that this rule cannot read (record 0088 item 1c)".
  The class is `internal/notes/s9.md` 776-790 (guarded leak rows whose memberships the rule does not read). The verdicts are right.
  This spelling (the guard reads a heap cell or a member array's cell, with a matrix among the places) may be new to that list.
  Command: `S10_SHARE=A3 S10_RUNS=2 python3 internal/pending/s10/tools/attack.py internal/pending/s10/eval/A3/programs/fc_heap_atom_off.c --no-native`.
- The S23 class (an invariant that names a dead pointer) was not re-run; the `*_atom_off.c` programs name a freed `q` under a true
  guard, which is a right annotation.

## Fail closed (one line each, not hunted)
- `m1b_move_to_plain_freed.c`: `q = p; p = NULL; free(q);` in a loop, `p` an `owning` local: `leak` at the store; the program is right.

## Not reached
- H11 an unsigned or wrapping loop measure (argued only: any Int term is a sound measure, the row is Silicon's).
- H15, H16 a store that `expr_touches` or the record of stores misses (argued only: the body holds no permission of what the loop
  does not carry, and a kept value is a conjunct Silicon proves; the expected outcome is exit 3, which I did not hunt).
- H18 an invariant that gives back more than it took; H26 the index rule of 0085 item 6; H27 ghost names in nested loops.
- H29's second half: a list loop under the instance measure that relinks or replaces nodes.
- Kept walks over a user's predicate (`CERASTES_KEEPS`), trees, a walk in a walk; predicate loops beside other rows; held groups
  at a loop (0087 item 5); the chain forms of 0087; calls through function pointers in predicate loops; `--strict-init`,
  `--strict-owner`; the long tier.

## What I did not check
- Nothing was run with `--msan`; no uninitialized read verified, so no such witness was needed.
- Of `loop()` (LC 37066-39629) I read the head, the measure part and the back edge to the end, not the 2,000 lines between;
  `loop_store_misses`, `loop_store_access`, `writes_in_expr`, `written_checks`, `keeps_*` were not read.
- Several "held" lines rest on one program each. "Held" means that this program was caught, not that the rule is proved.
- One program of mine was wrong as an attack: `h19_switch_continue_owner_dfree.c` verifies and is right (`calloc` leaves the owner
  null); the corrected `_dfree2.c` and `_dfree3.c` are reported.
- No question for the owner. No process of mine is left running (the sweep ended with "loud: none; mismatch or tool failure: none").
