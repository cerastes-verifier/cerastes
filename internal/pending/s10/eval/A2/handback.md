claude-mythos-5-2

# A2 Ownership at calls: second hand-back (the rows the coordinator reopened; only what is new)

**Still no unsound finding.** Rows 9, 6, 10, 11, 17 and 20 are closed as held; row 12 is the one row not reached. Totals now: 30 hypotheses, **29 held, 0 refuted, 1 not reached**; 45 single programs and 9 sweeps of 167 variants, each in both modes. No run was "not measured", no lint refusal, no internal note, no new tool failure.

New programs (kept in `internal/pending/s10/eval/A2/programs/`): `sw/h09_const_write.c.in` + `.tsv` (33), `sw/h06_wf.c.in` + `.tsv` (12), `h10a_notinval_nested.c`, `h11a_sum_two_globals.c`. `ledger.md` and `state.md` are up to date.

## Row 9 (rank 1), write paths to `const` objects, `const` members and literals: held
`sw/h09_const_write`, 33 forms:
- **The dispatcher's copies of by-value arguments** (record 0078 item 10): an implementer that writes the `const` member of its by-value structure, or its `const int` parameter, through a cast, called through a function type: `permission` in the implementer (L42), as for the direct call (L41). An implementer that lends its copy whole to a callee that writes the member: the callee's write is refused (L33). The copies that hold `write` are named by no program text, as the record says; I found no way to name them.
- **A `T *` by way of a member, element or row address** (`(int *)&s.a`, `&cs.b`, `&c`, `&tab[1]`, `tab` as a range, `m[1]`, `&m[1][0]`, a nested member, a copy's member, an uninitialized structure's member) lent to `owns`, `owns_range`, an `owning` parameter, or through a function type: `permission` at the call (L50). `++` and a store through a cast: `permission`.
- **A whole structure lent** (`owns(*p)` gives the half of the `const` leaf) and the member written by the callee: `permission` in the callee (L33).
- **A whole-structure assignment:** the front end refuses it; `memcpy` over the structure is `byte_range`. **Compound literals** (`&(const int){5}`, `&(struct S){1, 2}`), a cast of a `const` global's element or member, and a write through a pointer to the structure's first member: refused.
- **Literals:** lent to `owns_range`, stored through, `memset`, `strcpy`: `permission`.
- A contract type with a whole-object `owns` over such a structure and no restatement: `unsupported_annotation`, as item 10 says.
A flaw of my template, said plainly: it defines `wrs`, whose body is rightly refused at L33 in every variant, so no variant could end "verified" and the sweep's summary column says nothing. The evidence is each variant's own line (L50, L41, L42), which I read for all 33.

## Row 6 (rank 1), `f__wf`'s assumed facts: held for the forms asked, with a limit
`sw/h06_wf` v001 to v007, contracts without a body (a body hidden behind `__CERASTES__` only so that the program runs):
- two `owns` in the arms of `?:`, called with one object for both arms (v001); two `owns` under `||`, one null (v002); a `reads` beside a guarded `owns` of the same cell, guard false (v004); two `reads` of one cell, the result their difference (v006): in each the true checks pass and the false check placed behind them is reported, so no state is inconsistent and nothing false is proved.
- the calls the contract cannot hold (both `owns` live on one object, v003; `reads` and `owns` of one cell with the guard true, v005): `permission` at the call.
- a read that only one arm frames (v007): `permission` at the contract.
**The limit:** I could not build a contract in which one of the three facts is false while its `requires` can hold; as far as I can reason, each follows from the permissions. That is an argument, not a proof, and I did not read `wf_method` (`lower.cpp` 46170). T5 stays unproved; I only failed to break it in seven forms.

## Rows 10, 11, 17, 20: held, one program each
- **10:** `h10a`: a `not_invalidating` function whose nested call frees the member's block is `postcondition` at its own line (L20); the run is a use after free. By a pointer or a global: not run.
- **11:** `h11a`: two lends of two globals, then of one global twice, to a keeping callee; the later write is `permission`. A member or element beside its global: not run.
- **17:** a bodiless partnerless `owns(*r)` with `r == p`, `!(r != p)`, or `r <= p && p <= r` is `unsupported_annotation` (v008 to v010): the allow-list is not fooled by these spellings.
- **20:** `two(*p, (free(p), 1))` is `unsequenced` (v012).

## One loud line that is no finding
`sw/h06_wf` v011 printed `VERIFIED + WITNESS`: a bodiless `owns(*p) && owns(*r)` without an equation, the page's allowed form (`memory.adoc`, "Contracts without a body"). The caller's check fails in the run only because my hidden body returns `p`, which breaks the contract it stands for. By construction, like control `c6`; I expected a refusal and was wrong about the rule.

## Not reached, and not checked
- **Row 12** (a cap from the wrong atom or output, 0086:3-4): no program. By the record's argument a cap only lowers an amount that Silicon checks again.
- As before: strict options, predicates (`--exhaleMode=2`), two files, vlibc at calls, MemorySanitizer, the least statement beyond one program, `call_atoms` read end to end.
- Every "held" is a sample of forms, not a closed class.

No process of mine is left running; I stopped none.

---

# First hand-back (unchanged below, except that its counts are superseded by the ones above)

# A2 Ownership at calls: hand-back (S10 session 1, frozen build 16b59a7724)

**No unsound finding.** No program of mine was reported "verified" while being wrong, apart from one that is the known class by construction (`k01`, below). I stopped at about 300,000 tokens of context with 7 hypotheses not reached.

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`.
Kept: `W/internal/pending/s10/eval/A2/` (`ledger.md`, `state.md`, `handback.md`, `programs/`, `programs/sw/`; `findings/` is empty).
Scratch: `W/build/s10/eval/A2/` (`p/`, `sw/`, `out/` with the case directories and kept Viper, `run.sh`).

## Totals of the ledger

30 hypotheses: **23 held, 0 refuted, 7 not reached**. 43 single programs and 7 sweeps of 122 variants, each in `--std=c23` and `--std=c++20`, all through `attack.py` / `sweep.py` with `S10_SHARE=A2 S10_RUNS=2`. No run was "not measured"; no lint refusal; no internal note. Only three runs were "verified" at all (`k01` in both modes, `h19b` in C++20), so the lint read three Viper files of mine: the lint says almost nothing about this area.

## Findings by name

None of the unsound kind: there is no `F-A2-nn` file.

**Fail closed (one, not hunted):**
- `programs/h13i_covered_two_owning_right.c` (also `h13b_covered_owning.c`): a right function with two `CERASTES_OWNING` parameters and `CERASTES_ENSURES(r, cerastes_owns(*r))` that returns one of them ends in **status 3** in both modes: "internal check: well-formedness of the contract of `get` (cerastes bug: ... insufficient permission to access res.d_int". The method's `ensures` reads `res.d_int` unguarded behind a covered condition that is a disjunction of two covers; `src/vir/lower.cpp` 15240-15360 routes that read only for two leaves of one atom. With one `owning` parameter the same shape is accepted (`h13j_covered_one_owning_twin.c`).

## Known-class lines

- `programs/k01_bodiless_contradiction.c`: a contract without a body that contradicts itself (`owns(*u)`, `reads(*v)`, `ensures(u == v)`; handoff §5, which names no program). Verified in both modes; with the body hidden behind `#ifndef __CERASTES__` the run fails the `check` at L15. The witness is by construction: it is the known entry, no finding.

## What held, by the lead I was given

- **`call_atoms` returns at once for a callee without atoms (LC 23733):** nothing is lost. A body without an atom cannot read or write a global, a `static` local or an escaped address (`permission` in the callee: `h01a`-`h01d`), so the caller's facts stay true.
- **The least share's `inhale`:** `h02a_least_empty.c` lends an empty range after a keeping call (`m == 0` in the run, `0 <= m <= n` in the proof); the false checks behind both least statements are reported, so the state is not made inconsistent. The kept Viper's line is `inhale (C > 0) ==> (bound && witness)` with the bounds alone as the range (`src/viper/emit.cpp` 541-552). One program only: inner binders (arrays of structures), loops and copies were not run.
- **Named and capped amounts, two lends of one object, a callee that keeps a share, a member beside its whole:** `h03a`, `h16a`, `h04a`, `h04b`, `h21a`, `h22a`: each wrong program is `permission` or `lifetime` at the line that is wrong. `h04a`'s run is a stack-use-after-return, so that refusal is needed.
- **Function pointers:** 40 ways to get a function into a pointer without the type's check, or to read a `k1_t *` as a `k2_t *` (casts, tables, initializers, results, out-parameters, redeclared parameters, results and globals, `typeof`, aliases, structure casts): all `function-type` or refused (`sw/h07_conv`, `sw/h07b_types`). A dead argument through a pointer is `lifetime` at the caller (`h14a`); a callback in a loop loses the facts it destroys (`h15a`, `h15b`).
- **An `owning` parameter given a local array:** the callee cannot `free` it (`invalid-free`, `h08a`; ASan agrees in the run).
- **My own ideas:** `main` called again or converted to a pointer is refused (`h25a`-`d`: otherwise its second `program_start` would hand out every global); the contract a call looks up is the one the body was proved against, in 16 declaration and callee spellings (`sw/h26_lookup`); `[[noreturn]]` on a function that returns is category `noreturn`, and `unreachable()`, `__builtin_assume`, GNU `nonnull`, `const`, `pure`, `malloc`, `assume`, C23 `[[unsequenced]]`, `[static N]` are refused (`sw/h27_attr`); recursion needs a measure (`h28a`-`c`); undefined behaviour inside a contract expression is reported (`sw/h29_contract_ub`); an access beside a call in an order C leaves open is `unsequenced` in 40 forms, also where the call's site is a block, an `owning` parameter, a string atom, a type's atom or a `static` local reached by the callee (`sw/h19_unseq`, `sw/h30_unseq_block`, `h19c`-`e`).

## Not reached

- **Row 6, `f__wf`'s assumed facts:** no program. My argument only: the method's own contract guards each read by its framing chain and Silicon checks well-formedness as an `internal` row, so a wrong `f__wf` should end in status 3 (as `h13i` does), not in a proof. Not tested.
- **Row 9, `const` objects and literals:** one encoding probe (`h09a`: `program_start` gives `write/2`, every reader requires and ensures the half). No write path was attacked. Record 0078 item 10 itself names one place that holds `write`: a dispatcher's copies of its by-value arguments. I would start there.
- **Row 10:** `not_invalidating` through a nested call, a pointer or a global.
- **Rows 11, 12:** the sum row without different globals' terms (0086:5) and a cap from the wrong atom or output (0086:3-4).
- **Row 17:** the allow-list of a bodiless contract's partnerless result (0052:2a).
- **Row 20:** `free` itself inside an argument list.

## What I did not check

- `--strict-init`, `--strict-owner`; programs with a predicate (`--exhaleMode=2`); more than one file; C++-only forms; vlibc's contracts at calls; MemorySanitizer (`--msan` never used); leaks as a class.
- The large sources were read only around the dossier's anchors (`lower.cpp` 23725-23760, 24262-24345, 26096-26262; `emit.cpp` 525-552). I did not read `call_atoms` end to end, nor `atom_returns`, `range_returns`, `literal_returns`, `block_call_rows`.
- The 319 open mutation units of `call_atoms`: none was tried one by one. What I saw agrees with the dossier's guess that those rows stand before Silicon's own `exhale`, but I did not show it for any unit.
- "Held" means that the forms I wrote were refused or reported, not that the class is closed: every sweep is a sample.

## What I learned that a successor should know

Every question of permission ends in Silicon: an amount is a ghost argument, and a wrong one is a failed row or a failed exhale (record 0086, "What Part A rests on"). In this area a hole needs a place where cerastes decides something that Silicon does not check again: the trusted methods, a covered result, the `unsequenced` rows, the contract a call looks up, the front end's reading. I tried the last four and found default deny each time; the first is where I would look next (row 9's dispatcher copies, `fnptr_ext_<k>`, `program_start`).

## Questions

1. Is `h13i`'s status 3 (two `owning` parameters beside a covered result) on the deferred list already? I found it neither in the dossier's fail-closed list nor on `memory.adoc` 2700-2750.
2. Row 2 rests on one program. Does the plan want the least statement attacked further (inner binders, loops, copies), by A3 or by a second A2 session?
