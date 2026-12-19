# Part M's lint rows (record 0075 items 17 and 18): design (lint-owner-m, phase 1)

Status: design only; no file outside `$S/lint-owner-m/`, this file, the report and the state file was edited. `S` =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7`. Line numbers of `lint_viper.py` are
the tip's (`506c145d`; the copy I read is `$S/lint-owner-m/base/scripts/`), because `lint-owner-g` is editing the live
file. [R] = read in code or produced by a command this session; [I] = inferred.

`$S/design-m-vir.md` (il-analyst-m) and `$S/design-m-encoder.md` did not exist when I wrote this. Every exact text below is
**S61 (e)'s** (`internal/pending/m4.6/s1/s61/fixtures/s61_e_main_argvlive.vpr`), the spike's text of every row. Each place
where the encoder's text may differ is marked **[ALIGN n]** and collected in section 7. The rules compare against the text
of one builder function each, so an alignment changes one builder, not a rule.

## 0. Findings that shape the design

0.1 [R] **The base lint refuses the verifying S61 fixture at four lines and accepts every escape of item 17 as it stands.**
`CERASTES_JOBS=1 python3 -I scripts/lint_viper.py s61_e_main_argvlive.vpr` (scratch copy in `$S/lint-owner-m/fx/`) reports:
line 35 (`method program_start` "in a program with no `unique function GB_...`", `_lint_globals_rows` base line 2407),
lines 76, 77 and 81 ("a quantified loop `invariant` that is not one of decision 0059 item 8's four conjuncts",
`lint_quantified_rows` base line 15555: the two `write / 2` permission invariants and the `ARGV_LIVE` invariant); lines 78
to 80 (flags kept, range, values kept) and the entry/back-edge `assert forall ... acc(.., write / 2)` rows (69, 70, 100,
101) are accepted. So Part M needs **acceptance** work (the head, the call, the entry's invariants) and **pin** work (the
fact only in `program_start`).

0.2 [R] **Nothing in the base lint pins `ARGV_LIVE`, or any function of `domain Block`.** Probe files
`$S/lint-owner-m/probe1.vpr` to `probe3.vpr` (a Block domain with `ARGV_LIVE` declared twice and an `EXTRA` function; a
bodyless trusted method `leak(b: Block) ensures ARGV_LIVE(b)`; a bodied method with `requires ARGV_LIVE(b)`; a bodyless
`method leak() ensures false`) are each accepted: the output is only "no position map". So a trusted `ensures` that names
`ARGV_LIVE`, a second declaration and an extra domain function pass today. A bodyless method with a trusted-contract tag
is accepted by design (decision 0012 item 1: the contract of a function defined elsewhere); the lint pins only the
methods it knows by name (`alloc_*`, `program_start`, ...). [R] Every `domain Block` in `scripts/testdata/**/*.vpr` (339
files) holds exactly the eight fixed functions, `unique function GB_x(): Block` and `function LIT_k(): Ref`: a closed
list costs no existing file.

0.3 [R] Where an assumption can enter Viper (the set the pin must close for `ARGV_LIVE`): a bodyless method's `ensures`;
an `axiom` (in any domain); `inhale`, `assume` and `[A, B]` (all three refused today unless tagged, and by the sweep
below); a bodyless top-level `function`'s contract (refused today); a `define` macro (refused today, `DEFINE_WORD_RE`).
A `requires` of a bodied method is checked at its call sites; a bodied method's `ensures`, a loop `invariant`, a bodied
function's `ensures`, a predicate's body and an `assert` are checked. So **an occurrence of `ARGV_LIVE` creates a fact only
at `program_start`'s `ensures`**; every other occurrence is a use or a check. The sweep (rule S below) refuses every other
occurrence anyway (fail closed, and the briefing's pin). [I] Soundness does not depend on the load-row disjunct's text:
with no fact stated, the disjunct is inert.

0.4 [R] Existing machinery the new rules reuse: the masking pattern of `LiteralRows.view` and `ReadOnlyRows` (the rows a
rule read are blanked from the `Source` that the other rules read: `lint_vpr` base lines 20362 to 20367, 20475); `_exact`
(base line 9148: whitespace out, grouping parentheses kept) for every comparison of a trusted row (never `norm_viper`:
question 654's hole); `clause_texts`, `first_statement`, `trusted_tag`, `block_close_line`.

## 1. The model: one module section, run first, masks what it read

New section "The entry's arguments (record 0075 items 17 and 18)" with `lint_entry_args(src, decls, add) -> EntryArgs`,
called in `_lint_vpr_once` **before** `lint_literals` (base line 20362) and `lint_read_only`, which then read
`args.view(src)`; `src = lits.view(args.view(full))` at base line 20475 (so `full` keeps the lines for the position map
checks, as for literals). `EntryArgs`: `present: bool`, `a`, `v` (the formals' names), `call_text`, `masked: set[int]`,
`loop_rows: set[int]`, `body_rows: set[int]`, `view(src)`.

**present** (the one fact that makes the other rules apply): [I, by design] the file has exactly one `method program_start`
and its head is not `method program_start()` (it has formals). The rules below then decide whether that is the legal
entry; **no `ARGV_LIVE` anywhere and no head with formals are admitted unless every rule of A to E holds**, so
"`ARGV_LIVE` declared iff `program_start` has the two formals iff the entry calls it with its own two formals" is a
three-way equivalence the lint enforces (item 1's "refused when the program has no entry with parameters").

Helpers (shared with the unchanged rules, so the entry call is read in one place): `entry_call_texts(decls, src) ->
set[str]` returns `{"program_start()"}` when the head has no formals and `{f"program_start({A}, {V})"}` when it has;
replace the literal `"program_start()"` at the four sites that read the entry: `_lint_globals_rows` (base line 2641),
`lint_literals` (19400 and the message at 19540), `lint_read_only` (19861). The exact same function serves `lint-owner-g`'s
sites if it touches them (coordinate: my code phase starts on its commit).

## 2. Rule D: the declaration (brief item 1)

D1 `function ARGV_LIVE(b: Block): Bool` is one line of exactly this text (whitespace aside) **inside the accepted
`domain Block`** (`lint_domain`), **directly after the `function lvloc(b: Block): Ref` line** and before any `unique
function GB_` / `function LIT_k` line [ALIGN 1: the S61 position; the emitter fixes it]. No `unique`, no body, no
contract, no second declaration.
D2 It is declared **iff** `present`. A declaration with `present` false: refused at its line ("`ARGV_LIVE` declared in a
program with no entry that takes `argc` and `argv`"); `present` with no declaration: refused at `program_start`'s head.
D3 **Closed list of `domain Block`'s functions** (tightening, admits nothing new, 0.2 shows no file changes): every
function line of the accepted `domain Block` is one of the eight fixed texts in the emitter's order, `unique function
GB_<x>(): Block` (already `GB_DECL_RE`), `function LIT_<k>(): Ref` (already `LIT_DECL_RE`) or D1's line; any other function
line, a second copy of a fixed one, or a fixed one out of order, is refused. This is also the answer to "a second
declaration refused" for every name.
D4 **Any axiom that names `ARGV_LIVE`, in any domain**: refused by rule S (the sweep); the generic rule already refuses an
axiom that is not one of the four of `BLOCK_AXIOMS` (base line 911) and ghost domains admit no axiom (`lint_ghost_domain`
base line 14069), so S is a second layer for the axiom escape [R: both rules read in code]. The four axioms' exact text
cannot hold the word.

## 3. Rule P: `program_start`'s head and the entry's argument rows (brief item 2)

P1 **Head**: `method program_start(<A>: Int, <V>: Ref)` on one line (whitespace-normalized), `A` of the form
`p_<ident>__0` and `V` of the form `p_<ident>__1` (`<ident>` the C parameter names; `[\w$']+`), `A != V`; bodyless;
trusted tag with a reason; clauses are `ensures` rows and the final `decreases _` (what `lint_globals` already requires).
No other number of formals, no other types, no third formal [ALIGN 2: the formal names; S61 uses the entry's own names
`p_argc__0`, `p_argv__1`].
P2 **The rows**: one contiguous run of exactly 13 `ensures` clauses, in this order, each compared `_exact` to the text built
from `(A, V)` by `argv_start_rows(A, V)`. With `C(k)` = `loc(block_of(V), k).v_ptr_schar`, `W(k)` the fixed text
`forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + (A + 1)))) ==>` (S61 lines 36 to 48):
```
 1 ((-2147483648) <= A) && (A <= 2147483647)
 2 0 <= A
 3 V != null
 4 (V == null) || (((V == loc(block_of(V), offset_of(V))) && (0 <= offset_of(V))) && (offset_of(V) <= len(block_of(V))))
 5 (offset_of(V) + (A + 1)) <= len(block_of(V))
 6 W(k) acc(C(k), write / 2)
 7 W(k) acc(loc(block_of(V), k).d_ptr_schar, write / 2)
 8 W(k) loc(block_of(V), k).d_ptr_schar
 9 W(k) ((C(k) == null) || (((C(k) == loc(block_of(C(k)), offset_of(C(k)))) && (0 <= offset_of(C(k)))) && (offset_of(C(k)) <= len(block_of(C(k))))))
10 acc(lvloc(block_of(V)).lv, write / 2)
11 loc(block_of(V), offset_of(V) + A).v_ptr_schar == null
12 forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + A))) ==> C(k) != null
13 forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + A))) ==> ARGV_LIVE(block_of(C(k)))
```
Row 13 is **the only row that states `ARGV_LIVE`** and the only clause of the file that does at an `ensures`. The cell field
is `ptr_schar` (a `char *` cell; `v_ptr_schar: Ref` and `d_ptr_schar: Bool` must be declared fields, the existing field
reader). Shares are the literal `write / 2` of every permission row (never the whole, never another divisor: this is what
"no program can write argv" rests on; record 0075 item 17 "a read share"); no row grants anything about `argv[i][j]`
(the characters): rows 6, 7, 10 name only `V`'s block and the cells `loc(block_of(V), k)`.
P3 **Place** [ALIGN 3]: the run is the last rows of `program_start`, directly before `decreases _` (after the globals' rows,
the read-only groups and the literal groups). If the encoder puts it between the globals' rows and the literal groups the
rule is "directly before the first row that names `LIT_`"; the cost is one line. The run is **masked** (`args.masked`):
`lint_globals`, `lint_literals` and `lint_read_only` read `program_start` without it, so each keeps its own end-of-run
pattern (`X F{L} X* G+` at base line 19445 needs no change). A row that names `A`, `V` or `ARGV_LIVE` outside the run
(inside `program_start`) is refused by rule S and by `lint_globals`' own "a `program_start` row is `acc(<cell>.v_T)...`";
a run split by another row, one row short or long, or in another order, is refused at the first row that differs
("nothing more, nothing missing").
P4 `lint_globals` accepts the head with formals: `want_head` (base line 2419) is `method program_start()` or
`method program_start(<A>: Int, <V>: Ref)` with the `(A, V)` that P1 read; the early return "program_start in a program with
no `unique function GB_`" (base line 2407) is bypassed when `present` and P1 to P3 hold (a program of the entry alone has a
`program_start` with only these 13 rows, and `lint_views`' `has_globals` stays false: ordinary methods take no facts row,
which is what the encoder writes [I, `lower.cpp:13288` says the unit has a `program_start` for globals or literals; il-analyst-m
extends it]); the first-clause facts check (`clauses[0]`) applies only when `gbs`. A program whose `program_start` has
formals but fails P1 to P3 is refused once, at the head, with the first reason; the other rules still run (as for a refused
literal group).

## 4. Rule E: the entry method, its formals and its call (brief item 5)

E1 The entry is the one method with a body whose first statement (after the `var` lines) is **exactly** `program_start(A,
V)` with `A`, `V` the head's names in that order (`entry_call_texts`). Exactly one such call in the file (the existing "once"
rule, base line 2646) and no call of `program_start` in any other method or at any other statement (base line 2644's
message, reworded). [R] The base reads the call by `PROGRAM_START_CALL_RE` and `first_statement == ("program_start()", n)`.
E2 The entry's head is `method <name>(A: Int, V: Ref)` with `returns (res: Int)` as today: **the same two names and types as
`program_start`'s head, nothing else** (no third formal, no `Perm` formal). A method with those two formals that does not
start with the call is an ordinary method (it is not the entry; its `requires` are its own) and gets no exemption from the
global-facts rule. An entry whose formals differ from `program_start`'s, or whose call passes other actuals (`0`, `null`,
the copy `v_argv__1`, the arguments swapped), is refused at the call line ("the entry passes its own two formals").
E3 The entry's existing rules stay: no `requires` (base line 2652), no call of the entry (base line 2657), exempt from the
global-facts `requires` rule.
E4 [ALIGN 4] Order inside the entry: the call is the first statement and the parameters' copies follow (`lower.cpp:33323`
pushes the call before the copies, [R]); S61's text has the two copies first. If il-analyst-m keeps the spike's order the
rule becomes "the call is the first statement after the copies `v_<x> := <formal>` of exactly the two formals"; either way the
entry is read by one function (`entry_call_texts` plus `first_statement`), so the change is local.
E5 Whether a **non-entry** method can ever carry `ARGV_LIVE`: **no, in this lint**: sections D to S refuse the word in every
method but the entry's invariants (rule L) and, for the load-row disjunct (rule B), in bodies. [ALIGN 5] il-analyst-m's design
decides whether every method body of the program or the entry's alone prints the disjunct: if every method's, B below is
unchanged (it reads bodies); if the entry's alone, B adds "in the entry's body only" (stricter). A callee given `argv` holds no
`ARGV_LIVE` fact (no `requires` may name it), so its load of `argv[i]` fails the load row: fail closed.

## 5. Rule L: the entry's loop invariants (brief item 4)

For each `while` of the entry (and of no other method): its `invariant` clauses contain **either none or all three** of
the argument group, each exactly once, in this order (other invariants may stand between):
  L-v  `W(k) acc(loc(block_of(V), k).v_ptr_schar, write / 2)`   (S61 line 76)
  L-d  `W(k) acc(loc(block_of(V), k).d_ptr_schar, write / 2)`   (S61 line 77)
  L-a  `forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + A))) ==> ARGV_LIVE(block_of(loc(block_of(V), k).v_ptr_schar))`   (S61 line 81; the text of row 13 with `invariant` for `ensures`, whitespace aside)
The three lines are masked (the base's loop-conjunct rule refuses `write / 2` amounts: 0.1). The other invariants of the
argument range (flags kept, range, values kept: S61 lines 78 to 80) stay with the base rules, which accept them; the entry's
loop-entry and back-edge rows (`assert forall ... acc(.., write / 2)`, S61 lines 69, 70, 100, 101) are marked rows the base
accepts and Silicon checks. A group in a loop of another method, one of the three alone, twice, in another share or text,
or a loop of the entry whose group names another range, is refused at the offending line. A loop with none is legal
(Silicon then loses the permission and the verification fails: the lint must not refuse a conservative loop; a
**control** class in section 8).
[ALIGN 6] If il-analyst-m writes these rows with a ghost amount (a `Perm` snapshot `kv_...` as the base's loop places do)
instead of the literal `write / 2`, the base rule accepts them and L-v/L-d vanish; L-a stays.
Soundness [R, 0.3]: an invariant that names `ARGV_LIVE` is a **check** (exhaled at entry, re-established at the back
edge) and assumed only after havoc; it cannot add to what `program_start` states, so rule L is hygiene and fail-closed
text, not the soundness pin; the pin is P2 plus S.

## 6. Rule B: the load-row disjunct (brief item 3)

A body line (inside a method with a body) may name `ARGV_LIVE` only as the **last disjunct of the liveness conjunct of a
pointer use**, in exactly these shapes, with `X` an identifier and `LIVE(X)` built by `argv_live_forms(X, gbs)`:
  B1  `assert (X != null) ==> (LIVE(X))`
  B2  `assert (X != null) ==> (!((!(LIVE(X))) || (!(WF))))`   (the store form, `with_wf`: `lower.cpp:7430-7434`)
with, for a unit with no global, `LIVE(X) = ((perm(lvloc(block_of(X)).lv) > none) || ARGV_LIVE(block_of(X)))` (S61 line 92),
and with globals `LIVE(X) = ((perm(lvloc(block_of(X)).lv) > none) || (<G disjuncts>)) || ARGV_LIVE(...)` in the order the
lowering writes [ALIGN 7: `global_live_disjunct` is `lower.cpp:13676`, a left-nested `||` of `(lvloc(block_of(X)) ==
lvloc(GB_g()))` per global; where the `ARGV_LIVE` disjunct joins it is il-analyst-m's text]. The text is compared `_exact`;
the ARGV disjunct's `X` is the same identifier as the row's own (a row `assert (t__0 != null) ==> ((perm(lvloc(block_of(t__0)).lv) > none) ||
ARGV_LIVE(block_of(t__1)))` is refused). The `WF` part of B2 contains no `ARGV_LIVE`.
B3 **Loaded pointer only** [ALIGN 8]: `X` is a temporary `t__<n>` whose nearest earlier assignment in the same method is a
heap read `X := loc(...).v_ptr_<T>` (a pointer cell) with nothing between the assignment and the row but `assert` rows; this
is the text the spike writes (S61 lines 91 and 92) and what record 0075 item 17 calls "the load row of a loaded pointer".
If il-analyst-m prints the disjunct at every pointer use (`ptr_use` `lower.cpp:7403`, `struct_ptr_uses` `lower.cpp:19898`:
the two callers of `global_live_disjunct`) the rule is B1/B2 for any identifier `X` and B3 drops; the list of sites in
il-analyst-m's item 2 decides, and I will read the **emitted** files of Part M's tests before fixing X's grammar (a compound
term such as `loc(block_of(p), offset_of(p) + 1)` is refused until a real file shows it).
B4 Refused: the disjunct (or the word) in a program with `present` false (every row of B is applied only when `present`);
in an `assert` that is not B1/B2; in a `requires`, `ensures` or `invariant` of any method (the entry's rule-L line and
`program_start`'s row 13 aside); in an assignment, an `if`, `while`, `exhale`, `inhale`, `assume` or `fold`; as the first
disjunct, or with the operands of `||` swapped; negated; under another guard than `X != null`.
[R] The base lint does not read any load-row `assert` (they are checks Silicon makes: `viper_mutate.py`'s), so B is a new
reader. It is not a soundness pin (0.3) but the brief's "only in the load row" and the byte-identity claim for every other
program.

## 7. Rule S: the sweep (the pin) and the list of alignments

**S** After D, P, L and B have each added the lines they accept to `allowed`, every line of `src.code` that contains the
substring `ARGV_LIVE` (no word boundary: `ARGV_LIVEX`, a glued form) and is not in `allowed` is refused ("names `ARGV_LIVE`
outside its declaration, `program_start`'s row 13, the entry's loop invariant and a load row's disjunct; record 0075 item
17: it has no axiom and no body and one source"). Comments are not code (`src.code`); a string or `@` is already refused
(`STRING_OR_ANNOTATION_RE`, base line 20386); a `define` macro that could rename it is already refused (`DEFINE_WORD_RE`).
Every Viper construct of 0.3 that could assume it is therefore refused: a bodyless method's `ensures` (including another
method's copy of row 13), an axiom in any domain, an `inhale`/`assume` line (even tagged), a function or predicate that
names it, a second declaration, a `requires`/`ensures`/`invariant` of any non-entry method, the word in a program with no entry.

**Alignments to settle with il-analyst-m's and edg-backend-m's designs** (each changes one builder or one regex): 1 the
declaration's place in the domain; 2 `program_start`'s formal names (and whether they are the entry's); 3 the place of the 13
rows (last, or before the literal groups); 4 the entry's statement order (call, then copies, or copies first); 5 whether the
disjunct is printed in every method or in the entry only; 6 the argument loop rows with `write / 2` or a ghost amount; 7 the
text of `LIVE(X)` with globals; 8 which pointer uses carry the disjunct (loads only, or every use) and `X`'s grammar; 9 the
13 rows' exact text (the lint's builder is S61's; any difference is a change of one string).

## 8. Mutation classes (`lint_mutate.py`, new family `arg-*`, `ARG_CLASSES`) and twins (`test_lint_viper.py`, `EntryArgsTests`)

**Corpus**: `scripts/testdata/part_m/` (new): `argv_base.vpr` (+`.map`; the entry alone, one loop, S61's shape with the call
first), `argv_globals.vpr` (an `int` global and a string literal, so the three kinds of `program_start` rows meet),
`argv_two_loops.vpr` (two loops, one carries the group, one none), written by `make_argv_fixtures.py` from this design's text
(as `make_literal_fixtures.py` did for part C1), then the emitter's own `emitted_*.vpr` of Part M's tests' regeneration
replace or join them in the code phase. The map comes from `string_map(text)` as `LiteralBlockTests` does.

**Non-vacuity method.** The base lint cannot judge an entry file (0.1: it refuses the file as a whole), so "the base accepts
the mutant" is shown two ways. (i) **Direct, against the tip's lint**: every class that edits a file that is legal at the
tip is accepted by the base and refused by the new lint: `arg-decl-added`, `arg-live-elsewhere`, `arg-disjunct-no-entry`,
`arg-live-axiom` (the last is refused at the tip by the generic axiom rule: reported, not counted as a base hole) run over the
existing corpus (`--scope contracts`); probes 1 to 3 are the first three's evidence [R]. (ii) **By ablation, for the
classes over entry files**: each rule is a named function (`_argv_decl_problem`, `_argv_start_problem`,
`_argv_entry_problem`, `_argv_loop_problem`, `_argv_row_problem`, `_argv_sweep`); the twin patches one to `lambda *a, **k: None`
(`unittest.mock.patch.object(lv, name, ...)`) and asserts that the **same mutant is then clean**; so each twin fails if its
rule is weakened, and the new lint refuses what the ablated one accepts. A class whose mutants are refused by two rules
lists both and ablates both.

Classes (one change each; `T` = `--scope trusted`, reaches `program_start` only; `C` = `--scope contracts`; the rule that must
refuse is in brackets):
```
arg-decl-dropped          the declaration line removed                                   [D2]   T/C
arg-decl-doubled          the declaration twice                                          [D1,D3]
arg-decl-moved            the declaration after the `LIT_`/`GB_` lines or after the axioms [D1]
arg-decl-added            the declaration added to a file with no entry (base accepts)   [D2]
arg-decl-type             `: Int`, a `Ref` parameter, `unique`                           [D1]
arg-extra-function        another function in domain Block (base accepts)                [D3]
arg-axiom-added           `axiom a { forall b: Block :: ARGV_LIVE(b) }` in Block (with a tag), in a ghost domain  [S; also the generic axiom rule]
arg-head-formal-dropped   `program_start(A: Int)`; `(V: Ref)`                             [P1]
arg-head-formal-type      `V: Int` or `A: Ref`                                           [P1]
arg-head-formal-added     a third formal                                                 [P1]
arg-head-renamed          a formal renamed in the head only                              [P1,P2]
arg-row-dropped           each of the 13 rows in turn (row 13: the fact dropped)         [P2]   T
arg-row-doubled           each row twice                                                 [P2]   T
arg-row-moved             two adjacent rows swapped; row 13 before row 12; the run split by a global's row [P2,P3]  T
arg-row-regrouped         `clause-regrouped` (R1, R3) over rows 6 to 9, 12, 13, and a moved `||` in rows 4, 9  [P2: `_exact`]  T
arg-share-whole           `write / 2` of rows 6, 7, 10 as the whole permission           [P2]   T
arg-share-other           `write / 1`, `write / 3`                                       [P2]   T
arg-count-short           `A + 1` of rows 5 to 9 as `A`                                  [P2]   T
arg-count-long            `A + 1` as `A + 2`; row 12/13's bound `A` as `A + 1` (the NULL slot named) [P2] T
arg-argc-bound            row 2 as `0 < A`; row 1 with another bound                     [P2]   T
arg-null-row              row 11 with `!=`, or at `A + 1`                                 [P2]   T
arg-nonnull-reach         row 12 up to `A + 1` (contradicts row 11: the vacuity shape)   [P2]   T
arg-live-all              row 13 as `forall b: Block :: ARGV_LIVE(b)`                    [P2,S] T
arg-live-block            row 13's argument as `block_of(V)` or `block_of(C(k))` at `k` of another binder [P2] T
arg-live-field            `v_ptr_schar` as `d_ptr_schar` in row 13, 6 or 12              [P2]   T
arg-live-elsewhere        row 13's text as an `ensures` of a bodyless method, a `requires` of a method, an `ensures` of a bodied method, a function's `ensures`, a predicate body  [S] C
arg-call-dropped          the call removed (then program_start is unused)                [E1]   C
arg-call-actuals          swapped; a copy `v_argv__1`; `0`; `null`; the same twice       [E2]   C
arg-call-doubled          a second call (entry, then another method)                    [E1]   C
arg-call-moved            the call after the first statement; in a method that is not the entry [E1] C
arg-entry-formal          a formal dropped, retyped, added; a `Perm` formal              [E2]   C
arg-loop-row-dropped      one of L-v, L-d, L-a dropped (a partial group)                 [L]    C
arg-loop-row-doubled      one twice                                                      [L]    C
arg-loop-share            L-v at `write`, `write / 3`                                    [L]    C
arg-loop-group-moved      the whole group (three rows) copied into a loop of another method [L,S] C
arg-loop-group-dropped    the whole group dropped from a loop: a CONTROL (legal; never a hole; the verification fails, the lint must not refuse)  C
arg-disjunct-no-entry     the disjunct added to a load row of a file with no entry (base accepts) [B4,S] C
arg-disjunct-other-var    `ARGV_LIVE(block_of(Y))`, Y another variable                   [B1]   C
arg-disjunct-order        `ARGV_LIVE(..) || perm(..) > none`                              [B1]   C
arg-disjunct-guard        guard `X != null` dropped or another variable                  [B1]   C
arg-disjunct-contract     the disjunct in a `requires`, `ensures` or `invariant` row      [B4,S] C
arg-disjunct-nonload      the disjunct on a use of a local that no heap read assigned (only if ALIGN 8 keeps B3) [B3] C
arg-live-assume           `assume`/`inhale` of the fact with an `inhale-ok` tag           [S]   C
arg-live-value            `b := ARGV_LIVE(...)`, an `if` on it                            [S]   C
arg-live-comment          the word in a comment: a CONTROL (not code)                     --
```
Each class is generated from the row's own text (like `lit-*`: "a row is read by its text, the one the lowering writes"), with
counts per file pinned in `test_lint_mutate.py` (`ArgClassTests`: the classes are the listed ones and apart from the others;
each generates its mutants on the argument rows only; `arg-live-comment` and `arg-loop-group-dropped` are controls; a file
with no entry generates none of the entry's classes). The survey `lint_mutate.py --classes arg-row-regrouped,clause-regrouped
--scope trusted scripts/testdata/part_m` must report 0 accepted.

**Twins** (`EntryArgsTests` in `test_lint_viper.py`; each edits the base text so exactly one rule refuses, names the line and a
fragment of the message, and a second assertion shows the ablated rule accepts it). One per class above plus the clean
cases: the three base files clean; the S61 text with the call moved after the copies (accepted iff ALIGN 4 says so); two
loops, one carrying the group (clean); a program with a global and a literal and the entry (clean: the rows of the three
kinds coexist); the **hand-made escapes** an auditor will try, each a twin:
 1. the fact in another method's `ensures` (bodyless and bodied) .................. S (and P2's "only row 13")
 2. an axiom in `domain Block`, in a ghost domain, an `axiom` with the word in a comment ...... S, `tagged_axiom_lines`
 3. the disjunct in a program with no entry (the declaration present, then absent) ... D2, B4, S
 4. a regrouped row (`forall k :: (A && B) ==> R` as `A && (B ==> R)`; a moved `||` in row 4 or 9) ...... P2 `_exact`
 5. a second `program_start` call (in the entry; in another method; the same actuals) ... E1
 6. the call with the copy or a constant as an actual ...... E2
 7. a second `program_start` declaration (the second without formals) ...... `len(ps) != 1` (P1)
 8. an extra row between rows 12 and 13, or `ensures false` last in the run ...... P2
 9. a global's row placed between the argument rows ...... P3
10. the word glued (`ARGV_LIVEX`, `xARGV_LIVE`) or in an `inhale` line ...... S
11. the facts of a literal stated about `V`'s block (`LIT_1` rows naming `block_of(V)`) ...... `lint_literals` R3/R4 and P2 (not in run)
12. the declaration after `lvloc` with a body-like `{ true }` ...... D1

## 9. Rows with no twin, and what is redundant

`program_start` is a bodyless trusted method: Silicon checks none of its rows, so **the lint is the only check of every one of
the 13 rows** and each needs a lint twin (section 8) **and**, for the verifier, a must-fail C twin whose failure follows from
the row's absence (the test-mutator's, `test-mutator-m`; the S61 fixtures give four: `nonnull_fail` (row 12, S61 line 81's
invariant fails), `read_fail` (a read of `argv[i][j]` fails `permission`, row 6's and 7's reach), `vacuity_fail` (no row
contradicts another), `loadrow_fail` (row 13 and the disjunct)). [I] Rows whose absence a C program can show: 2, 3, 5 (an
out-of-range index `argv[argc]` verifies only with 5), 6 to 10 (a read `argv[i]` verifies only with them), 11 (a loop to the
NULL), 12 (`argv[i] != 0` below `argc`), 13 (the load row). Rows 1 and 4 (the `int` range of `argc`, the well-formedness of
`V`) are needed only by a program that uses the range (`argc` against `INT_MAX` in a dead branch) or `V` as a pointer value
in a row that asks `WF`: [I] a twin exists (an `if (argc > 2147483646) return *p;` with `p` null, verified only with row 1) but
the test-mutator decides; **I do not claim a C twin for row 4** (`WF(V)`'s guard `V == null ||` is implied by row 3, the
lint pins the row's text anyway).

## 10. What the lint cannot pin, for the soundness auditor

* That `ARGV_LIVE` holds only of the argument strings' blocks in every real execution: this is item 17's argument (C23
  5.1.2.3.2 (2)); the lint pins that **nothing but row 13 states it** and that no axiom or body defines it.
* That no program can `free` or end the argument strings' blocks: no permission is granted over `argv[i]`'s cells (rows 6 to 10
  are over `V`'s block only, at `write / 2`); pinned by P2's exact text.
* That the 13 rows are consistent (a contradictory `program_start` makes everything verify): Silicon's vacuity twin
  (`argvlive_vacuity_fail`) and the test-mutator's row-by-row twins; the lint pins the text, so a change of text is a refusal.
* That the C source has these parameters: the lint reads the Viper (the entry's formals), as it reads a global's initial value.

## 11. Edits the code phase makes (for the orchestrator's scheduling)

`scripts/lint_viper.py`: the new section (about 350 lines); `_lint_globals_rows` (head, early return, call reading: three
places); `lint_literals` and `lint_read_only` (`entry_call_texts`: four places); `_lint_vpr_once` (two lines: run first, view);
the module docstring. `scripts/lint_mutate.py`: `ARG_CLASSES` and about 45 generators; `scripts/test_lint_viper.py`:
`EntryArgsTests`; `scripts/test_lint_mutate.py`: `ArgClassTests`; `scripts/testdata/part_m/` and `make_argv_fixtures.py`.
**Nothing else changes; every existing program's lint result is unchanged** (the new rules apply only when `present` or when
a line holds the word): proof in the code phase by `lintcmp.py --base <archive of the tip> --new $W scripts/testdata` (0
newly refused) and `lint_viper.py` over `$S/base/vpr`. D3's closed list is the one tightening; 0.2's survey shows no file it
refuses.
