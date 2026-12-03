# test-mutator report 1 (Step 0, task 1), M4.5e2 session 1, 2026-12-02 16:5x to 17:05 UTC

All test and probe runs: lane `work` (6 jobs, capped table, outside the window), the lane's `build/cerastes` (md5 68a9376d..., equal to
`build/e2-frozen/cerastes`; checked before the runs), base commit b9a35f5c, `git status --short` empty in the lane
when last checked, after R3 (not re-checked after the later pin runs; only untracked files under `build/` were added) (my files are under the lane's untracked `build/s0/`). Nothing under `src/`, `scripts/` or any existing
test touched. **One command ran in another lane, by mistake of procedure, and it only listed a directory:** `box_lane.sh
run base sh -c 'ls build/e2-base/regen | head -5; ls ... | wc -l'` (3 s) to see the baseline's layout; every later
read of the baseline went by `ssh` into its files (grep and one python scan, read-only, `nice`), no run in lane `base`.
**Two accidents with the pin runs (both disclosed):** (1) my first copy of the staging pins into the lane's
`build/s0/pins/` used a glob that also took eleven EXISTING `reject_owns_block_*.c` tests (measure, old, twice,
two_args, zeroed, ...), so `run_tests.py` over that directory ran them once too (all PASS; they are unchanged tests, a run
outside the budget); (2) removing those copies was refused by the permission check, so `build/s0/pins/` (Mac and lane) still
holds them: leave them, they are untracked scratch under `build/`. The final pin run used a fresh directory `pins2` with
exactly the eight staging pins. Not run: `--check-headers` over the new staging pins (the lane's tree does not hold them; the
preflight runs it), anything on the Mac.

## R1 (ran; `run_tests.py -v` over the five files, 9 runs, 9 PASS, 18 s; and `build/cerastes verify` for the texts; exit statuses of the verify calls were not captured except where stated)
Every row is what section 11 says. Today's diagnostics:
| file | row | today's text (tag) |
|---|---|---|
| tests/memory/negative/array_reject_pointer_arith.c | L12 `return p + 1;` | rejected unsupported_expression: "pointer arithmetic, `p + i` (M4.5e2, decision 0059 item 1)" |
| same | L17 `return p - q;` | rejected unsupported_expression: "a difference of pointers, `p - q` (M4.5e2, ...)" |
| same | L22 `return p < q;` | rejected unsupported_expression: "an ordering comparison of pointers (M4.5e2, ...)" |
| tests/memory/negative/reject_struct_member_arith.c | L15 `&s.x + 1` | rejected unsupported_expression: the `p + i` text |
| tests/memory/negative/global_address_arith_cpp.cpp (c++20 only) | L12 `&g + 1 == &h` | rejected unsupported_expression: the `p + i` text |
| tests/memory/negative/global_array_reject_expressions.c | L37 `g + i` | rejected unsupported_expression: the `p + i` text (its other five rows L31, L41, L47, L52, L57 also as expected) |
| tests/memory/negative/array_one_past_read.c (stays) | L13 `*e` | `error permission`: "reads `*e` without owning it: the object it points to may have ended" |
Both modes where the header says both: all PASS.

## Flips P list (read from the baseline's kept maps in ~/cerastes-e1e2/base/build/e2-base/regen; read, not run)
The four message sites in `src/vir/lower.cpp` (read: `deref` 6921, the leaf store loop 7115, `store` 7505, `cell_write`
13441) all end in "without owning it: the object it points to may have ended" (category `permission`). Baseline scan
(script build/m4.5e2/s0/flipsp_scan.py, run once on the box over the maps with nice; per-file rows in
build/m4.5e2/s0/flipsp-map-files.txt: map file, then `kind/read-or-write/body-or-contract=count`):
- **3,981 kept map files hold at least one such row = 2,065 distinct programs** (tests/memory 1,849 incl. its
  negative/ directory, doc/modules/ROOT/examples 161, tests/vlibc 47, tests/long 8).
- The count depends on which forms of place get the new clause; the row text names the place in backticks, so the
  classes (rows, then programs, then map files):
  * plain `*p` (place starts with `*`): 1,633 read rows + 2,437 write rows; 1,134 programs, 2,195 maps;
  * `p[i]` element places: 2,321 + 4,269 body rows (and 16 contract rows); 592 programs, 1,143 maps;
  * `p->x` / `s.x` member places: 4,068 + 3,787 rows; 768 programs, 1,486 maps;
  * the anonymous "the object the pointer points to": 29 + 38 rows; 27 programs, 47 maps;
  * "in `f`: reads ... " contract rows (a different site, `__wf` rows): 52 + 16 rows, 6 programs, 12 maps.
  Strictly the plan's "plain `*p`" (star plus anonymous) is **1,145 programs / about 2,242 maps**; if `p[i]` and
  `p->x` (which go through the same `deref`/`store`/`cell_write` code and say the same text) also take the clause, it is
  the full 2,065 programs / 3,981 maps. **A question for the orchestrator before A5 is written: which classes?** (Fail
  closed either way: a message only; but Flips P's "inverse rule" proof and the 200-file sample depend on it.)
- **Other variants of the same four sites, not counted above** (a `permission` row with a different tail; they
  are the named-array and global branches of `deref`, `store` and `cell_write`, and `cell_write`'s non-store branch;
  baseline rows over all maps): "writes X without owning it: a callee may have kept its object" 6,862; "reads X
  ... a callee may have kept its object" 3,249; "reads X without owning it: `f` needs `reads(..)` or `owns(..)` in its
  contract" 2,140; "writes X ...: `f` needs `owns(..)` in its contract" 728; "in `f`: reads X ... a callee may have kept
  its object" 200. Does the clause go on these too (a named array's one-past address cannot be dereferenced either)? The
  plan's "plain `*p`" suggests no; I did not count programs for them.
- Not matched (different texts, not Flips P's unless you say so): "writes X without owning every element of it: the
  object it belongs to may have ended" (300 rows), "writes a member of the compound literal ... its object may have
  ended" (51), and the `lifetime` rows ("uses X after the object it points to may have ended": 9,213).
- Text quoted outside the maps (the grep for Flips P's docs, as the plan asks the orchestrator to do; I read, did not
  edit): doc/modules/ROOT/pages/error-messages.adoc:676; tutorial/pointers.adoc:49, 87, 141; tutorial/structures.adoc:43
  (all four console blocks quote a write or read of `*p`/`*q`/`p->y`). `scripts/testdata/lint_step/*.vpr.map` (lint-owner's)
  hold six lines of it (`a[1]`, `gq[1].n`, ... : element and member places). No `*.golden` file holds it. internal/handoff.md:359
  and tests/README.md:449 mention the phrase in prose.

## R2 (ran: `build/cerastes verify` on each probe, both modes; probes under build/m4.5e2/s0/probes/, outcomes in
build/m4.5e2/s0/r2-outcomes.txt and r2-outcomes-2.txt)
| form | probe | outcome today (both modes the same) |
|---|---|---|
| `q++`, `++q`, `q--` (local), `p++` (parameter), `(*pp)++` (cell) | r2_postinc.c | 5 rows `rejected unsupported_expression`: "an increment or decrement of a pointer" (exit 2 measured once, in c23, for this file) |
| `q += 1`, `q -= 1`, `p += 1` | r2_pluseq.c | `rejected unsupported_expression`: "the operation eok_padd_assign" / "eok_psubtract_assign" (the text names no session) |
| `p + 1` in a contract | r2_contract_padd.c | `rejected unsupported_expression`: the `p + i` text (M4.5e2, 0059 item 1) |
| `owns_range(p + 1, 2)` | r2_range_at_offset.c | `rejected unsupported_annotation`: "of something other than a pointer parameter ..." |
| `owns_range(&p[1], 2)` | r2_range_at_address.c | same text, `unsupported_annotation` (the `&p[e]` text of range_reject_address_in_contract.c is for `&p[1] != p`) |
| `owns(p[1])` | r2_element_atom.c | `rejected unsupported_annotation`: "an atom on one element, `owns(p[i])`: M4.5e2" (the existing array_reject_element_atom.c covers it) |
| `owns_block(a[1].q)` in a requires | r2_owns_block_element.c | `rejected unsupported_annotation`: "a local or an element: M4.5e2, decision 0054 item 2" |
| `owns_block(&p[1])` in a requires | r2_owns_block_element_addr.c | `rejected unsupported_expression`: the `&p[e]`-in-a-contract text |
| `owns_block(a[1])` in a loop invariant (array of pointers) | r2_owns_block_element_invariant.c | `rejected unsupported_annotation`: "in a loop invariant of something other than a pointer variable ... (a local or an element: M4.5e2, record 0054 item 4)" |
| `owns_block(p)` of a plain local pointer variable in a loop invariant | r2_owns_block_local_invariant.c | **verified** (not a rejection: a local pointer variable is a "pointer variable"; with `*p` uninitialised it is `error uninitialized` at the loop) |
| `owns_block(p)` inside `CERASTES_CHECK` | r2_owns_block_local.c | `rejected call_in_annotation`: owns_block is not allowed in a check (not an M4.5e2 form; recorded only) |
| `[[cerastes::owning(3)]] int *p` on a local | r2_owns_block_count_local.c | `rejected unsupported_annotation`: "an owned range beyond a parameter: M4.5e2, decision 0060 item 13" (existing reject_owning_count_local.c) |
| question 343, `callee(&p[n])` with a callee of no atom on it (`void callee(struct P *q) {}`) | r2_q343_pass.c | **exit 3 (measured in both modes)**, `internal check: Silicon's own check of the precondition of callee ... loc(block_of(p), offset_of(p) + n) != null && offset < len ==> len(member(..,0)) == 1 && len(member(..,1)) == 1 might not hold` at the call's line (L15) |
| question 343, `return &p[n];` from a function returning `struct P *` | r2_q343_return.c | **exit 3 (measured in both modes)**, `internal check: the pointer a function returns is well-formed ... Assert might fail` at the return's line |
(Recorded only: the harness cannot pin an exit 3.) The exit status of the other rejecting probes is not recorded per probe
(`r2-outcomes.txt`'s `[rc ]` fields are blank: a zsh-vs-bash slip in my loop); that they are exit 2 rests on the staging pins
passing the harness, which requires exit status 2 for `rejected` (tests/README.md), plus the one c23 measurement above.
`r2-outcomes.txt` holds a first version of the q343-pass probe (with `(void)q;` in the callee); the final outcomes of that probe and
of the two `owns_block` loop probes are in `r2-outcomes-2.txt`, and the local-object probe's in the text above. A first version of the pass probe with `(void)q;` in the callee also
printed a true `lifetime` error at the callee: the body must not use `q`.

**Staging pins written** (first seven files in tests/memory/negative/, each `// mode: c23, c++20`, `// Pins:` and a
`// Pre-registered from record 0065 ...` line; I ran them once from build/s0/pins in lane work: **14 runs, 14 PASS,
3 s**; no new run is slow):
| file | rows (registered before the run; every line is the line of the construct; today's tag) |
|---|---|
| reject_ptr_step_incdec.c | unsupported_expression @ L17, L25, L33, L40, L49 (`q++`, `++q`, `q--`, `p++`, `(*pp)++`); retired by Part B |
| reject_ptr_step_compound.c | unsupported_expression @ L15, L23, L30 (`q += 1`, `q -= 1`, `p += 1`); retired by Part B |
| reject_contract_pointer_add.c | unsupported_expression @ L10 (`p + 1 != p` in a requires); retired by Part C |
| reject_range_at_offset.c | unsupported_annotation @ L10 (`owns_range(p + 1, 2)`); retired by Part C |
| reject_range_at_element_address.c | unsupported_annotation @ L10 (`owns_range(&p[1], 2)`); retired by Part C |
| reject_owns_block_element_contract.c | unsupported_annotation @ L14 (`owns_block(a[1].q)`); stays rejected (M4.8) |
| reject_owns_block_element_loop.c | unsupported_annotation @ L14 (`owns_block(a[1])` in an invariant); stays rejected (M4.8) |
**Eight files in all, not seven:** on review I probed the shapes that reach the "a local or an element" text of
`encode.cpp` 14023 (the `ok` condition admits a local pointer variable, a local with steps, and an address root only with a
load), in one file `r2_owns_block_local_object.c`, both modes: `owns_block(a)` of a local array (L28) and `owns_block(&s.q)` of a
local structure's member (L42) in a loop invariant are `rejected unsupported_annotation` with that text (exit 2 in both modes
measured); `owns_block(&x)` of a local scalar is a different rejection (`unsupported_expression`, "the address of `x` in an
annotation, where the code never takes it"), not pinned. The eighth pin is `reject_owns_block_local_object.c`
(`unsupported_annotation @ L20, L34`; a loop invariant; the form stays rejected, home not stated by section 7 item 1: **my
reading, to confirm**). So `owns_block` of a local pointer variable verifies; of a local ARRAY or a local object's member it is a
rejection; the shapes tried: plain local pointer (verified), `a[1]` of a local array of pointers (rejected), `a` the array
(rejected), `&s.q` (rejected), `&x` (other text). Eight files, 16 runs, 16 PASS, 3 s (from build/s0/pins2).
Pin homes: the `Pins:` lines of the two element pins and the local-object pin say that the home (M4.8) is my reading of
section 7 item 1 (`owns_block(pp[i])` is its M4.8 row; `owns_block(a[1].q)`, a member of an element, and `owns_block` of a
local array are not obviously listed), for the orchestrator to confirm.
Their `twin:` lines point at existing positives (array_sum_two.c, range_get_set.c, heap_block_then_load.c,
owning_field_loop_local_written.c; all exist). Note for the orchestrator: the last two (`owns_block` of an element)
are my addition beyond "p++ and p += i" (R2 asked for `owns_block` of an element); the plan's section 11 does not name
them, so they may be dropped if you do not want pins outside section 11. The `Pins:` lines of the first two say "retired by
Part B"; the files named in section 11's Flips B ("the staging pins of `p++` and `p += i`") are these two.

## R3 (ran: `scripts/rejections.py build/m4.5e2/s0/rejected-base.txt --bin-dir build/e2-frozen -j 6`, 24 s; the run was backgrounded under `time`, so its exit status was NOT captured: the record was written and `build/m4.5e2/s0/r3.log` has no MISMATCH line (0 matches) and no failure line)
total 2,720 runs, 4,114 lines: tests/scalar/negative 1,030 runs / 1,070 lines; tests/memory/negative 1,353 / 2,688;
tests/vlibc/negative 76 / 79; tests/annotations/negative 0 / 0; tests/annotations (frontend-error) 261 / 277.
Skipped notes: 11 tests that run on macOS only and 2 front-end tests with no expected error. The record (copied to the
Mac) is build/m4.5e2/s0/rejected-base.txt, md5 9b0178941f36c6a0f067decb8e6afc99; it was taken on the tree WITHOUT my
eight staging pins (they are under build/ in the lane), so a later `--base` comparison shows them as added unless
the comparing run excludes them. The lane's `git status --short` was empty after the run.

## Not run / for the orchestrator
- Not run: `--check-headers`, any compiler cell (Task 2). (The one `ls` in lane `base` is disclosed at the top.)
- The inline script that rewrote the seven first pins' `@ L<n>` from their `<- here` markers (new files only) was not kept at the
  time; a copy is at build/m4.5e2/s0/fix_expect_lines.py.USED-DO-NOT-RERUN. The eighth pin's lines were written by hand.
- Needs your decision: the Flips P class question above; whether the three `owns_block` pins (element in a contract, element in
  an invariant, local object) stay and their home; the staging pins sit
  in the worktree uncommitted (eight files, tests/memory/negative/) (the orchestrator cuts commits).
- Housekeeping: I put one scratch script on the box in /tmp and removed it; files under ~/cerastes-e1e2/work/build/s0/ (untracked).
