# Re-read M2 (M4.6 session 7): the fix of Audit M's should-fix 1 and 2, notes 3 and 9

Auditor: soundness-auditor, read-only. Start 05:16:44 UTC, report written 05:27 UTC (inside the 20-minute box).
Subject: `git diff refs/tmp/m4.6-s7-m refs/tmp/m4.6-s7-m2` (69e18ce1 -> 47e5bf4e; 4 files), binaries `$S/frozen/m2/`
against `$S/frozen/m/`. W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = $W/build/m4.6/s7,
A = $S/audit-m-wt, P = /tmp/claude-1000/s/069860729182/scratchpad/am2 (every probe, log, Viper file and mutant of this re-read).

## Verdict: PASS. Blocking list: empty.

No program was found for which a wrong verdict is possible, and no accepted program's Viper changed. Two should-fix
items (both fail closed), six notes. The advisor was not called.

## Should fix

1. **The measure's test does not tell the fix from the backstop.**
   `$W/tests/memory/negative/main_args_reject_decreases.c:1,9` (`// expect: rejected cerastes-unsupported_expression @ L9`;
   the measure is on line 9, the line of `int main(...)`). frozen/m (no fix) prints
   `line 9: error #cerastes-unsupported_expression: the entry function 'main' has parameters other than ...` (the backstop,
   at the function's line); frozen/m2 prints `line 9: error #cerastes-unsupported_expression: a measure on the entry
   function 'main' ...`. Same tag, same line, both modes: the test passes on both binaries, so a mutant that deletes the
   new loop of `give_main_entry_args` (`$A/src/backend/encode.cpp:6783-6790`) survives the suite. Forms that do tell them
   apart (run on both): the measure on its own line (`$P/p/a4_two.c`: frozen/m L3, frozen/m2 L4 and L5) or on a
   prototype (`$P/p/a2_proto.c`: frozen/m L5, the definition; frozen/m2 L3, the clause). Fix: a second test in one of
   those layouts (not an edit of the registered file).

2. **One user form still reaches the checker's backstop (Audit M's note 5, now reproduced; not new in this fix).**
   `$A/src/backend/encode.cpp:6732-6757` `names_formal` answers false below depth 200; `$A/src/vir/check.cpp:1273`
   `mentions_formal` has no limit. `$P/p/d3_deep99.c`: `int main(int argc, char **argv)
   CERASTES_ENSURES(!...!(argv == NULL) || argc >= 0 || argc < 0)` with 99 `!` (also 150): exit 2,
   `line 3: error #cerastes-unsupported_expression: the entry function 'main' has parameters other than `int argc,
   char **argv`, or does not hold the one `reads_range(argv, argc + 1)` clause`, on frozen/m and frozen/m2 alike; with
   60 `!` the encoder's own refusal (`an `ensures` of "main" that names `argv``, L4). Fail closed, false text, at the
   function's line. Fix: `names_formal` answers true (or the encoder refuses) when it meets its depth limit.
   So the answer to "can any clause or form on this entry still reach the backstop" is: a measure no longer; this one yes.

## Notes

1. Pre-existing crash, outside this fix: an `ensures` over a parameter nested 205 `!` deep ends in SIGSEGV (exit 139),
   in an ordinary function too (`$P/p/e1_fn205.c`, `e3_argc205.c`, `d3_deep205.c`), on frozen/base, frozen/m and
   frozen/m2; 150 levels and a global-only operand (`e2_void205.c`) are fine; 260 levels get the encoder's "nested
   deeper than 256 levels". gdb: unbounded recursion in `cerastes::vir::Checker::expr` (`check.cpp:6195`, `Ctx::Ensures`).
   No verdict is printed (fail closed), but it is a crash and not a diagnostic at a C line.
2. The marker text (note 3) is pinned by no test that tells old from new: `main_args_reject_marker_fn.c`
   (`unsupported_declaration @ L9`) passes on frozen/m too (same tag and line, the other text). The harness checks tag
   and line; nothing to do unless texts are ever checked.
3. A function marker written on a prototype is reported at the definition's line (`$P/p/b5_fn_proto.c`: marker L3,
   report L5; with the new text). The same kind as old note 9; not asked for.
4. `internal/encoding.md:510` says the measure is refused "with the text of the parameterless entry's": the texts differ
   (`a measure on the entry function 'main' (decision 0028 item 5: ...; record 0075 item 17)` against `a `requires` or a
   measure on the entry function 'main' (decision 0028 item 5: ...)`), and the parameterless one is the checker's, at
   the function's line (`$P/p/a9_void.c`, L3, unchanged). The tag is the same.
5. The bound's report now shares a line with other reports of the same tag, and `reject` keeps one per (tag, file,
   line): `$P/p/c5_block.c` (a block-scope prototype with `[3]`) printed 3 errors on frozen/m (L5 "this kind of
   declaration", L9 bound, L9 mismatch) and prints 2 on frozen/m2 (L5 bound, L9 mismatch). Exit 2 both.
6. `$A/tests/memory/negative/main_args_reject_decreases.c` (the audit worktree's copy) still holds the guessed tag
   `contract_on_main`; the live tree's file holds the first-run correction with its reason (question 160), and the live
   tree has three tests the audit worktree lacks (`main_args_reject_bound_proto.c`, `_bound_proto_two.c`,
   `_marker_fn.c`). I ran the live tree's four files.

## The five questions

**1. Does each fix do what its item asks.**
- Should-fix 1 (measure): yes. frozen/m2 refuses at the clause's own line, tag `unsupported_expression`, text
  `a measure on the entry function 'main' (decision 0028 item 5: program_start is inhaled once; record 0075 item 17)`:
  on the definition in C and C++ (`a1.c`, `a1x.cpp`, L3), on an earlier prototype (`a2_proto.c`, L3, definition L5),
  on a later redeclaration (`a3_later.c`, L5), two clauses (`a4_two.c`, L4 and L5, 2 errors), two operands
  (`a19_dec_bad.c`), a measure naming `argv` (`a18_dec_argv.c`). Each was the backstop's text on frozen/m.
  With an `ensures` naming `argv` or a `requires` beside it the other refusal is printed (`a5`, `a6`: exit 2).
  A loop's measure in the entry is untouched (`main_args_count.c`: Viper identical, below); the parameterless entry,
  `n::main(int, char **)` and an ordinary function with a measure are unchanged (`a9_void.c`, `a10_ns.cpp`: Viper identical).
- Should-fix 2 (four cases): yes, see question 4.
- Note 3 (marker text): yes. On the function: `an annotation (`owning`, `ref_to_uninit`) on the function "main"`
  (`b1_fn.c`, `b4_ref_fn.c`, `b5_fn_proto.c`, `b6_fn_later.c`); on a parameter, or on both: the old text (`b2`, `b3`).
  The two tests in sequence have the old single test's condition, so the refused set is the same.
- Note 9 (bound's line): yes. Prototype L3, definition L5: frozen/m L5, frozen/m2 L3 (`c1_proto.c`, C++ `c1x_proto.cpp`);
  a later redeclaration (`c3_later.c`: L3 -> L8); a header (`c4_hdr.c`: `"c4_hdr.h", line 1`); `[static 1]`
  (`c10_static_bound.c`: L4 -> L2); the second of three prototypes (`c8_two.c`: L7 -> L4); a typedef'd function type
  (`c7_typedef.c`: L6 -> L4). Bound on the definition, or on both: the definition's line, as before (`c2_def.c`, `c6_both.c`).

**2. The backstop.** Besides the measure forms above, on frozen/m2: a `static` local in the entry is accepted, no
backstop (`a12_static_local.c`; `add_static_local_atoms` runs after `give_entry_args`; the acceptance shows it adds no clause to the entry);
`_Noreturn` (`a "main" declared not to return`), `CERASTES_PURE` (EDG #404), `CERASTES_LEMMA` (EDG #65),
`argv[restrict]` and a third parameter are refused at their lines; a predicate instance in the `ensures` is refused by
the instance rule (`d1_pred_ens.c`, L11). By reading: the writers of `decreases_` after `give_main_entry_args`
(encode.cpp:11079, 44809) need a `requires` instance or a call cycle through `main`, both refused earlier.
The one form found: should-fix 2. Not determined: `deallocates`, `trusted_reason`, `result_init` on the entry (by
reading they need an allocator-shaped library routine, no body, or a function marker; not probed beyond the marker).

**3. The array bound: only the line.** By the diff: the same declarations in the same order, the same test
(`dt->kind == tk_array && !dt->incomplete`), `reject(unsupported_declaration, d.pos, text); return false` where
`refuse(text)` was `reject(unsupported_declaration, at, text); return false`. `reject` (encode.cpp:5783) drops a report
only under `cx_.suppress` (as before) or when the same tag is already reported on that line (then a report exists):
every program refused before is refused. By runs: the ten bound probes are exit 2 on both binaries; `c9_ok.c` (`char
*[]`, `char **` prototypes) is accepted by both with identical Viper; note 5 is the one visible side effect.

**4. The four cases.** frozen/m2's self-test: `4665 lowering cases written, 1323 rejection cases checked, 0 problems`
(frozen/m: 1319). Mutants rebuilt by me in `$P/mut/` from `$A/src/vir/check.cpp` (il-analyst-m3's scratch sources are
identical to `$A/src/{vir,viper}`, `diff -rq` silent; linked with its other objects):
- control (a comment changed): 1323 checked, 0 problems;
- `a.c != nullptr ||` dropped: `FAIL (rejection) marej_offset ... got 0: (none)`, 1 problem;
- `a.string_atom ||` dropped: `FAIL marej_string_atom ... got 2: `cerastes_string` in a `pure` function, ...`, 1 problem;
- `|| a.implicit_atom` dropped: `FAIL marej_implicit_atom ... got 2: an implicit range permission atom`, 1 problem;
- `!m->predicate` dropped: 0 problems (survives; equivalent, `m->verified()` holds `!predicate`);
- `m->verified()` and `!m->predicate` dropped: `FAIL marej_predicate ... got 5`, 1 problem.
il-analyst-m3's report is exact, its remark on the predicate case included. `marej_offset` differs from the accepted
hand-built clause only by `range_atom`'s sixth argument (the offset `c`), by reading and by the "got 0".

**5. Accepted programs' Viper.** Both binaries, `--cerastes_verify_selftest=silicon_timeout`, `.vpr`, `.map` and the
printed output compared (`$P/cmp.sh`, results in `$P/cmp/`):
- the 61 `main_args_*` files of `$A/tests/memory{,/negative}`, c23 and c++20 (119 runs, 84 with Viper): 117 identical;
  the 2 that differ are `main_args_reject_decreases.c` (the intended text, no Viper);
- 120 parameterless programs (every 9th file of `$A/tests` and `$A/doc` with `int main()` or `int main(void)`; 106
  with Viper): 120 identical;
- the self-test trees of the two binaries: 9330 files each, `diff -rq` silent.
The diff adds no inhale, assume or axiom (the one new string naming "inhaled" is a diagnostic's text).

## Reproduced, and not

Reproduced: `frozen/m2/SHA256` (3 OK) and the README's src hash on `$A` (e8aa1167...); the diff's four files; every
probe result of edg-backend-m2's report that I re-ran in my own files (measure, marker, bound; its "identical for all
except main_args_reject_decreases.c" on 61 files where it ran 47); all five mutant results of il-analyst-m3 and its
self-test total; the four live tests' expect lines on frozen/m2, both modes (bound_proto L10/L12, bound_proto_two
L11/L13, marker_fn L9, decreases L9).
Not reproduced: edg-backend-m2's "Other clauses on this entry that reach the backstop: none found" (should-fix 2 is one).
Not run by me: Silicon (0 runs: the Viper is byte-identical, so no verdict can differ); `scripts/format.sh --check`;
record 0075 (f)'s categories by a run (the two tests that pin them, `main_args_local_read_chars.c` and
`main_args_store_char.c`, expect `out-of-bounds` and `permission` on one line, as (f) says).

Machine use: at most two processes at a time; no Silicon; 6 scratch compiles of check.cpp (about 27 s each); one gdb
run. No process of mine is left (`ps` checked: the `regen_vpr.py` run on frozen/m2 is another agent's). Nothing was
written outside P.
