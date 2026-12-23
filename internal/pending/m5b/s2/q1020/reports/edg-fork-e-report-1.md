# edg-fork-e, report 1 (2026-12-23, about 20:00Z)

**Outcome: both commits are on `cerastes-1021` (worktree `.claude/worktrees/m5b-fork-1021`), not pushed, tree
clean.**

- `57b3da70b7` `--separate_pp_tokens` (feature macro `EDG_SEPARATE_PP_TOKENS`). [R]
- `602e10f496` `pp_value_wraps` no longer reports a literal that does not fit its type. [R]

## Evidence
- Brute force (`pin1021/brute.py`): every pair of about 90 (C) and 98 (C++) token spellings through 16 joints,
  including `##`; `--c23`/`--c++20` with clang 21: 117930 + 137714 cases, **0 failures** (8 C++ cases are errors of
  the front end itself: digit separator, raw string). Same with gcc 15 emulation. `--c11`/`--c++17` without the
  tokens and `__VA_OPT__` those modes lack: 102658 + 117866, 0 failures. Without the option, base binary: 809 (C) and
  1527 (C++) failures. [R] Not covered: three or more tokens in one joint, non-UTF-8 sources.
- Without the option, `-E` output of the 34 brute files is byte-identical to the base. With the option, the
  compile diagnostics of 6 of them are identical to the base's. [R]
- All 148 `GH-*.sft.c*` (cpfe), base against new: only the new and changed tests differ. New: 30 failures on base;
  the 3 left on the tip are `GH-spec-only-empty-decl-c` and fail on base too (sft2 splits its options at `:`). [R]
  Under `cpfe-cp` only the pp-separate and pp-wrap tests were run: all pass. EDG's own harness and recordings: not
  run.
- The audit's probes `j1.c`, `j1.cpp` print `sizeof é` with the option, `sizeofé` without; `j3.c` stays `sizeofé`
  (there it is a real paste in that reading). [R]

## `pp_value_wraps` after commit 2 (`--diag_error=pp_value_wraps`) [R]
- `99999999999999999999999 == 200376420520689663u`: **still reported** (the conversion of the literal changes its
  value); the group is taken.
- `18446744073709551616u > 0`: **no diagnostic at all**, the group is taken. The front end reads the value as
  written; gcc warns "integer constant is too large for its type", reads 0 and takes the other group; clang errors.
  Also silent: `== 0`, `99999999999999999999999 == 200376420520689663` (no `u`), `0x10000000000000000 > 0`.
- `9223372036854775808 + 1 > 0` and `18446744073709551616u < -1`: reported.
- cerastes's own error covers the silent ones at today's pin: `build/cerastes verify` gives
  `ambiguous_source_text` for the source literal (`tests/scalar/negative/source_integer_above_u64_in_if.c`), for a
  `##` that forms one in a `#if`, and for one given by `-D`. [R] So after the pin move cerastes's rule is the only
  guard for these; it must not be dropped on the strength of `pp_value_wraps`.

## Choices you may want to change
1. **A `##` that gives no token** needs a separator only where the glued characters read differently in a file:
   `//`, `/*`, `??`. The front end reads pasted text by longest match (checked: `G(+,+=)` is `++` `=`), so other
   invalid pastes read the same again. There an end-of-token marker is put in at expansion time, so white space
   shows the boundary; the paste warning and the compile errors are unchanged.
2. **One boundary white space cannot show:** a `\` token at the end of an output line (`#define B(x) x`, `B(\)`)
   splices the next line when read again, blank or not. It is an error under the option (such a program is invalid
   anyway). With `-C` a block comment line ending in `\` gets the same error (over-refusal; cerastes does not use
   `-C`).
3. Command-line error with `--no_token_separators_in_pp_output`, pcc preprocessing, traditional Microsoft
   preprocessor (those glue tokens by text).
4. A `#include` line that is passed to the output keeps its header name unsplit (the line's no-separator flag wins).
   That path needs `--pass_stdarg_references_to_generated_code`, which this configuration rejects: **not run**.

## For the cerastes side (the pin move)
- Give `--separate_pp_tokens` to both preprocess runs whose outputs are compared; the compile run does not need it
  (tokens and diagnostics are the same).
- Blanks can appear doubled and at places the base output had none; compare tokens, not text.
- Observation, unchanged by this work: outside a macro definition the front end reads `##` as two `#` tokens (and
  `%:%:` as two `%:`), so an expansion prints `# #`.

Files: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s2/pin1021/upstream-section.md`,
`.../pin1021/brute.py` (logs `brute-*.log`), `.../pin1021/all-base.txt`, `all-new.txt`; binaries `stock/bin` (tip),
`base-bin` (`4af5462523`), `c1-bin` (`57b3da70b7`).
