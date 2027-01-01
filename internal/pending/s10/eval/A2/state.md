# A2 state (evaluator claude-mythos-5-2)

## How to run
- Scratch: `build/s10/eval/A2/` (`p/` single programs, `sw/` sweep templates and tables, `out/` case directories, `run.sh` a condensed runner over `attack.py`).
- `build/s10/eval/A2/run.sh <files>` prints one line a program (both modes) and the SUMMARY; a sweep: `S10_SHARE=A2 S10_RUNS=2 python3 internal/pending/s10/tools/sweep.py <t.c.in> <t.tsv> --out build/s10/eval/A2/out/<name> --jobs 2`.
- A kept `.vpr` is `out/<file>/c23.vpr` (also for a program with errors).

## What I learned about the code (so that a successor need not re-derive it)
- Every permission question ends in Silicon: an amount is only a ghost argument (0086 "What Part A rests on"); a wrong amount is a failed row or exhale. So a hole needs a place where cerastes itself decides something Silicon does not re-check: trusted methods, `covered` results, the unsequenced rows, the contract a call looks up, the front end's reading.
- Globals: no function touches one without an atom (h01a); `main` gets them from `program_start`. `const` globals and literals exist at `write/2` in the whole program (program_start gives the half; every reader's method requires and ensures the half with the values).
- A `covered` result (`ensures(r, owns(*r))` over a `static` local): the method's ensures is `!(loc(GB_s,0) == res) ==> acc(res..)` and then `res.d && range` unguarded; the caller already holds the static at `write` by its implicit atom.
- `main` cannot be called or converted to a pointer (refused, unsupported_expression).
- Function types: every conversion form I tried is registered or refused (40 variants).

## Done (see ledger.md)
- 30 hypotheses: 23 held, 0 refuted, 7 not reached. No unsound finding; one fail-closed case (`h13i`), one known-class program (`k01`).
- Sweeps: `sw/h07_conv` (22), `sw/h07b_types` (18), `sw/h19_unseq` (25), `sw/h26_lookup` (16), `sw/h27_attr` (17), `sw/h29_contract_ub` (12), `sw/h30_unseq_block` (12).

## Next (for a successor), in the order I would take them
1. Row 9: `const` objects and literals, the write paths: a cast in an argument, a `const` member of a local lent whole (`owns(*p)` gives the half; record 0078 item 10), a dispatcher's copies of by-value arguments, which the record itself says hold `write` ("no program's text names them"): try a by-value structure with a `const` member through a function type.
2. Row 6: a contract whose framing needs one of `f__wf`'s assumed facts (two guarded `owns` atoms that may be one place; a `reads` place beside a `const` half). Expect status 3, look for status 0.
3. Rows 11 and 12 (0086:3-5): only amounts; by the record's argument a wrong one is status 3. Low rank.
4. Row 10: `not_invalidating` with `owning` members and a nested call.
5. Not in my list and not tried: `--strict-init`/`--strict-owner`, programs with a predicate (`--exhaleMode=2`), two files, vlibc's contracts at calls (`memcpy` with overlapping ranges), MemorySanitizer.

## What did not pay
- Anything that is only a question of permission amounts: Silicon re-checks each (an exhale), so the outcome is an error or status 3.
- Function-type identity, contract lookup across declarations, attributes and builtins, evaluation order beside calls: default deny everywhere I looked.

## Second leg (after the coordinator's message): rows 9, 6, 10, 11, 17, 20 closed
- `sw/h09_const_write` (33), `sw/h06_wf` (12), `h10a`, `h11a`: all held. Totals now 29 held, 0 refuted, 1 not reached (row 12, a cap from the wrong atom or output: only amounts).
- The "Next" list above is done for its items 1, 2 and 4 in the forms the ledger names; still open: row 12; `not_invalidating` by a pointer or a global; the least statement with inner binders, in loops and copies; item 5 (strict options, predicates, two files, vlibc at calls, MemorySanitizer).
- A trap in my own template: `h09_const_write.c.in` defines `wrs`, whose body is rightly refused (L33) in every variant, so read each variant's own line (L50, L41, L42), not the summary.
- `f__wf`: I could not build a contract in which one of its three facts is false while the `requires` can hold; each follows from the permissions. A successor who wants to go on needs `wf_method` (LC 46170) read in full, which I did not do.
