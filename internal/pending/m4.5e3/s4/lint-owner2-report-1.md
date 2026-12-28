# lint-owner2 report 1: the lint for Part F3, Commit 5 (M4.5e3 session 4)

W = the worktree m4.5e3; S = W/build/m4.5e3/s4; O = S/lint-owner2. No commit. `counsel` calls: 0 of 3. No permission denied. Verifier runs of my share: 0 (every program was emitted with the
`silicon_timeout` hook).

## For the orchestrator
1. **Snapshot f3 = a579ef1a23 holds `scripts/lint_viper.py` behind W by three edits** (the site-bounds rule's order, the lemma head, the lemma's `ga_` binding). On the blob of the snapshot
   `LeafFramingRealTests.test_s1_the_sites_of_a_global_structure_and_a_global_array` fails in three subtests. Land the files as they are in W.
2. **A second refusal of legal text stood behind the lemma head**: the body rule of a lemma refused `ga_g__0 := loc(GB_g__0(), 0)` (6 lines in `forall_global_contract_forms.c` and `_forms_wrong.c`).
   Admitted: exactly `ga_S := loc(GB_S(), 0)`, `GB_S` declared, `var ga_S: Ref` in the method, at the start of the body. It writes no memory.
3. **F2 wants a fresh agent**: my context is far past the 350k of common.md. Start: `O/f2-notes.md`; `S/f2-wt/scripts` holds the F3 lint as of 15:47Z (copy W's again for the two lemma edits).

## LINT F3 READY
Blobs in W: `scripts/lint_viper.py` d2cc051db4, `scripts/test_lint_viper.py` e198c2a33a, `scripts/lint_mutate.py` c2cd65aae2, `scripts/test_lint_mutate.py` 4a8ff8c3bc; testdata `scripts/testdata/fq/`.
Not run: `scripts/run_selftests.py`, `check.sh`, `format.sh` (no C++ of mine).

## Question 1985 (a), Commit 5 (as the orchestrator relayed the owner's answer)
`scripts/test_lint_viper.py`: `("loc(GB_g__0(), q0)", None)` of `test_the_one_trigger_parser` and `loc(member(loc(GB_g__0(), q0), 0), 0)` of `test_the_leaf_receivers_over_a_slot_are_trigger_terms_of_the_one_parser`
moved from refused to accepted (with the root read); `loc(GB_g__0(), q0 + 1)` and `loc(GB_g__0(), q1)` joined the refused ones. No other assertion of HEAD changes. The two F2 entries are untouched.

## What changed (all mine)
`scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/testdata/fq/` (README; 13 new `.vpr` with maps, `git add -N`).

### Older false refusals (the tool accepts these; no corpus file had them)
- `len(..) == N` read through any depth of parentheses (`gs.t.a` under `owns(gs)`).
- A callee's quantified clause at a site with two range atoms: each read is a chain of two membership tests.
- A loop's invariant that names a user quantifier and a `pure` application together (the obligation line's prior).
Fixtures `app_beside_clause`, `callee_two_ranges`, `len_four_levels`; `ThreeTextsTheToolAcceptsTests` (a twin each).
- `fq-leaf-old` now changes every copy of its clause (Audit OL), with a test.

### F3 rules (each admits the printed form only)
- A trigger term, ghost root, index (`q0`, `(q0 +- c)`, no `offset_of`), tie and antecedent over `GB_g()`; declared blocks only; a method's `requires`, `ensures` and call/return rows only
  (not an `invariant`, a `check`'s rows, a `pure` function).
- A test of a slot against a global block is the whole array, `0` and `len`, in every quantifier or ghost line (a narrowed one reads the dummy for a held element).
- In a `requires` or `ensures` of a method that holds `g`, a read chain over `g`'s slot holds `g`'s own test.
- A read with no binder through the block argument (`a[r]`, `p[2].x`, `b[0]`) is admitted behind its own test (a leaf: as a place of its tests), never bare.
- Facts (a), (b) (slot `e`, only `hv_e<n>`), (d) (`0 <= s && s < N` over a `reads` atom and partner), never (c). Framing rows of a global array's scalar class: each disjunct is the exact test of the slot
  against an atom of the ghost's state (formal-root scalar rows stay unjudged, as before). Global arrays of structures: type from `program_start`'s witness, framing rows as for leaves.
- Item 10 at `g` (found by running the drafts): the callee's clause at the block in an application's guard, and fact (ii)'s guard V over the block's ghosts.
- One cell field per block (also through `ga := loc(GB_g(), 0)`).
- A lemma with no parameter (`(amt_0: Perm)`) and a lemma's `ga_` binding.
Tests `GlobalArrayArgumentTests`; 9 mutation classes `fq-block-*` (FQ classes 42 -> 51, the count pin renamed with it).

## Run (TMPDIR on the disk for every run after 14:30Z)
| run | result |
|---|---|
| test_lint_viper.py whole, final files, 8 shards | 3480 of 3480, 274 classes, OK (16:57Z) |
| test_lint_mutate.py whole, 3 shards (its files are final; the lint's two later edits are lemma rules, which no mutation class reads) | 223 of 223, 49 classes, OK |
| test_viper_tokens.py (its files unchanged) | 126 OK, 1 skipped |
| the self-test output of the frozen f3 binaries, every file with a quantifier, a ghost or a leaf table | 496 of 496 clean (with the `fqg_*`) |
| every test and doc example of Commit 5 in W (24 files, with the carriers landed 16:32Z), emitted in both modes on W's build | 40 of 40 clean |
| S/base/vpr, S/f3-v0/st and S/f3-v0/vpr, the files a change of this lint can reach | clean, see below |
| `fq-block-*` mutants over the block fixtures | 314, 0 lint clean |
| T-S's planted F3 faults `x_global`, `x_noatom` (hand-built, framing rows marked `permission`) | refused |

**What "can reach" means, and what was not linted.** A change of mine can only reach a file with `forall q`, `hvq_`, a leaf table, or a `len(..)` fact that the old 3-level pattern missed: 7,205 of the
42,081 files of the three directories. Each distinct (Viper, map) of those was linted once, clean: 4,285 of S/base/vpr's quantifier and `GB_` files (code of 13:45Z, item 10 in), 74 (`GB_` with a
quantifier) and 2,494 more on the final F3 code of 14:59Z. **The other 34,876 files were not linted by me**: no changed line of the lint is reached by them. check.sh lints them.

## What the lint does not see (for record 0082 item 11; carriers: mutator-carriers)
| limit | carrier I name |
|---|---|
| the same wrong global in every place of a clause | the must-fail rows over two globals (`fqg_two_globals_fail`; `forall_global_contract_wrong`, `_facts_wrong`) |
| a framing row of a block class dropped whole | an unframed read of `g` under a quantifier (`forall_global_contract_wrong`, permission rows) |
| call and return rows: the chain's tests are not asked to hold the array's own | a caller that establishes a false clause (precondition rows of the same file) |
| a wider disjunct over a global block in a FORMAL root's scalar framing row (only its bounds are read) | none of its own: scalar formal rows were never judged |
| a no-binder leaf read over a global array of structures: its place tests are not read | none |
I showed none of these carriers by a mutant run of the tool.

## Next
F2 (Commit 6): `O/f2-notes.md`.
