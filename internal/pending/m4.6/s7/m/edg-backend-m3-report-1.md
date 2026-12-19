# edg-backend-m3 report 1 (M4.6 s7, fix-m3)

Outcome: both items done, frozen as `$S/frozen/m3/` (README last). Regression identical to frozen/m2 except the deep form, as expected.

## Changes (files: src/backend/encode.cpp, internal/encoding.md)
1. Should-fix 2 [R]: `names_formal` (encode.cpp ~6732) now returns true at `depth > 200` (null still false), with a comment. Its one caller is the `ensures`-names-`argv` check (give_main_entry_args), so a tree too deep to search is refused by the encoder's own text at the clause's line instead of reaching the checker's backstop.
   Probes (auditor-m2/p/d3_deep{60,99,150,205}.c, build/cerastes after the fix, c23): all four print `line 4: error #cerastes-unsupported_annotation: an `ensures` of "main" that names `argv` ...`. frozen/m2 on d3_deep99.c printed the backstop's `line 3: unsupported_expression: the entry function 'main' has parameters other than ...` (the untrue text). 60 levels already agreed on both.
2. Note 4 [R]: encoding.md ~510 now says the measure is `unsupported_expression` at its clause, "the same tag as the parameterless entry's but a text of its own". Checked in code: check.cpp:1359 text is "a `requires` or a measure on the entry function ..."; encode.cpp's is "a measure on the entry function 'main' (decision 0028 item 5 ...; record 0075 item 17)". I also corrected the code comment at encode.cpp ~6788 (it said "has the text of the parameterless main's").
Not touched: re-read M2 note 1 (checker crash ~205 levels), as told.

## Freeze [R]
`$S/frozen/m3/`: cerastes, cerastes-fe, cerastes-vir-selftest, SHA256, README (src tree sha256 319b15fc853a901bfdf629011b13e2fe2bc0bfa61ff2b94dc5cc0a1b678eed87, 2026-12-19T05:31Z; the tree includes other agents' edits at that moment). Built through the flock, -j 6. `scripts/format.sh --check`: 136 files conform.

## Regression [R]
`$S/edg-backend-m3/cmp.sh` ran every `tests/memory/main_args_*` and `tests/memory/negative/main_args_*` file (68 files now, not 65: the test-mutator added some), c23 and c++20 (c++20 only for .cpp), with `--cerastes_verify_selftest=silicon_timeout --keep-vpr=...`, on frozen/m2 and frozen/m3; compared the full output (with exit code), the .vpr and .vpr.map (86 Viper files each side). Result: identical for every file but one: `tests/memory/negative/main_args_reject_ensures_argv_deep.c` in c23 (old: the backstop's unsupported_expression at line 9; new: the encoder's unsupported_annotation at line 10, the clause). Its c++20 output is the encoder's refusal on both. Outputs in `$S/edg-backend-m3/cmp/`.

## Processes
None left running by me (checked `ps`; the python/sleep shells seen belong to other agents). No commits, no test edits. State: `$S/edg-backend-m3-state.md`.
