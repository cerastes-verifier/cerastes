# Re-read M3 (M4.6 session 7): the fix of re-read M2's should-fix 2 and note 4

Auditor: soundness-auditor, read-only. Start 05:32:40 UTC, report written 05:36 UTC (inside the 10-minute box).
Subject: `git diff refs/tmp/m4.6-s7-m2 refs/tmp/m4.6-s7-m3` (47e5bf4e -> dcfefa72; src/backend/encode.cpp, internal/encoding.md),
binaries `$S/frozen/m3/` against `$S/frozen/m2/`. W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6,
S = $W/build/m4.6/s7, A = $S/audit-m-wt, P = /tmp/claude-1000/s/069860729182/scratchpad/am3 (every probe and output of this re-read).
The advisor was not called.

## Verdict: PASS. Blocking list: empty.

No wrong verdict is possible from this change (its only new effect is a refusal), and no program that is accepted by
both binaries changed its Viper. But the answer to "does it refuse only what it should" is NO: one should-fix.

## Should fix

1. **The fix also refuses the entry's deep `ensures` that does not name `argv`, with a text that is untrue for it; these
   were accepted on frozen/m2.** `$A/src/backend/encode.cpp:6739-6742` (`if (depth > 200) return true;`), used at
   `:6780`, text at `:6784`. An `ensures` of `main(int argc, char **argv)` over `argc` only, whose VIR tree is deeper
   than 200, now gets `line 4: error #cerastes-unsupported_annotation: an `ensures` of "main" that names `argv` ...`
   (exit 2). On frozen/m2 the same files reach Silicon (exit 3 under `silicon_timeout`, Viper written). Measured thresholds
   (m2 accepts, m3 refuses from here on):
   - C, `!...!(argc == 0) || argc >= 0 || argc < 0`: 63 `!` accepted by both, 64 refused by m3 (`$P/t/argc63.c`, `argc64.c`;
     also 70, 80, 90, 95, 99-102, 110, 150 in `$P/p`, `$P/q`; re-read M2's own `$S/auditor-m2/p/e3_argc150.c`: m2 exit 3, m3 exit 2);
   - C++, same form: 197 `!` accepted by both, 198 refused by m3 (`$P/t/xargc197.cpp`, `$P/q/xargc198.cpp`..`xargc204.cpp`);
   - C, `argc + 0 + 0 ... >= 0 || argc < 0`: 190 terms accepted by both, 196 refused by m3 (`$P/t/plus190.c`, `plus196.c`).
   Fail closed, at the clause's line, so not blocking; it is the same class as the item it fixes (a refusal whose text
   is false), moved from "names argv, told about parameters" to "does not name argv, told it names argv", plus a narrower
   accepted set. No test pins this form (`main_args_reject_ensures_argv_deep.c` names `argv`), and
   `internal/encoding.md:510` still says only "holds an atom or names `argv`".
   Two ways out, either is enough: (a) no limit in `names_formal` (the checker's `mentions_formal`, check.cpp:1273, has
   none, and `expr_tree.cpp:341` caps source nesting at 256 levels), which refuses exactly the clauses that name `argv`;
   (b) keep the limit, but give the limit its own true text ("nested deeper than ... levels") and a test over `argc` only.
   Not determined for (a): that the 256-level cap bounds the VIR depth for every form (I measured about 3 VIR levels per
   C `!`, 1 per C++ `!` and per `+`); a run of an `argv`-naming clause just under the cap in C would settle it.

## Notes

1. `tests/memory/negative/main_args_reject_ensures_argv_deep.c` (in `$A`) tells m2 from m3 in c23 only: in c++20 its
   99 `!` are under the old limit and both binaries print the encoder's refusal (identical output). The c23 mode
   does discriminate (m2: `unsupported_expression` L9, m3: `unsupported_annotation` L10), so the file is not vacuous.
2. Side effect, in the right direction: re-read M2's `d3_deep205.c` and `e3_argc205.c` (the entry, 205 `!`, C) ended in
   SIGSEGV (exit 139) on m2 and are now refused by the encoder (exit 2, L4) before the checker runs. `e3_argc205.c` gets
   the untrue text of should-fix 1. The crash itself is untouched, as told: `e1_fn205.c` (an ordinary function) is exit
   139 on both.
3. Note 4 of re-read M2 is fixed as asked: `internal/encoding.md:510` and the comment at `$A/src/backend/encode.cpp:6788`
   now say "the same tag ... but a text of its own"; that matches check.cpp's and encode.cpp's two texts as M2 quoted them
   (read, not re-run).

## The two questions

**1. Does it refuse only what it should.** By reading: `names_formal` has one caller outside itself
(`$A/src/backend/encode.cpp:6780`, grep over src/backend, src/vir, src/viper, src/driver), inside `give_main_entry_args`,
which has one caller (`:44662`), reached only for `is_global_main(r)` with parameters and `main_entry_form_.count(r) != 0`.
A `true` there only reports and returns false (no `set_entry`, no `give_entry_args`): it cannot accept anything, and it
cannot touch any function but this entry, nor any clause but its `ensures`. It sits in the `else` of `holds_atom`, so a
clause with an atom keeps the atom's text. So: nothing new is accepted; what is newly refused is the entry's `ensures`
deeper than 200 VIR levels, whether or not it names `argv` (should-fix 1).
By runs (c23 unless said), m2 against m3, output, `.vpr` and `.map` compared:
- an ordinary function with a deep `ensures` naming `argv` (99, 101, 150 `!`; also beside an entry with parameters,
  `fnmain*.c`; 150 in c++20): identical, Viper identical;
- the parameterless entry with a deep `ensures` (99, 101, 150; M2's `e2_void205.c`): identical;
- the entry naming `argv`: 60 identical (encoder's text on both); 98, 99, 100, 101, 150: m2 the backstop
  (`unsupported_expression`, L3), m3 the encoder (`unsupported_annotation`, L4), the intended change; c++20 at 99 identical.

**2. Does any accepted program's output change.** Of programs accepted by both: none found. 231 runs
(`$P/list.txt`: the 68 `main_args_*` files of `$A/tests/memory{,/negative}` in c23 and c++20, and every 11th file of
`$A/tests` and `$A/doc` with `int main()` or `int main(void)`, 110 files), 172 with Viper: 230 identical in output,
`.vpr` and `.map`; the one that differs is `main_args_reject_ensures_argv_deep.c` in c23 (intended, no Viper).
Programs accepted by m2 and refused by m3: those of should-fix 1.
The diff adds no inhale, assume or axiom and no encoding rule (one early return and comments).

## Reproduced, and not

Reproduced: `frozen/m3/SHA256` (3 OK); the README's src hash on `$A` and on the live tree (319b15fc..., both); `$A` HEAD =
refs/tmp/m4.6-s7-m3 (dcfefa72); edg-backend-m3's probes d3_deep60/99/150/205 (99 and 205 on its files, 60 and 150 on
mine): the encoder's text at L4 on m3; its regression result (68 files, one difference, the deep test in c23).
Not reproduced: its sentence that a tree too deep to search "is refused ... instead of reaching the checker's backstop"
as the whole effect: clauses that never would have reached the backstop are refused too (should-fix 1).
Not run: Silicon (by the brief; so "accepted on m2" means Viper written and Silicon reached, not "verified");
`scripts/format.sh --check`; the self-test binaries (the change is in the back end only).

Machine use: one process at a time, about 600 short `cerastes verify` runs, no Silicon. No process of mine is left.
Nothing was written outside P.
