# test-mutator-667b report 5: the generated reader check on c6 (hook only, no Silicon, 3 workers; nothing running)

**Outcome: no miss.** Every shape that gcc-16 or clang-21 (g++-16, clang++-21 for C++20) shows live is refused by c6. [R: `gen3/result1.c6.txt`, `gen3/result2.c6.txt`; `readergen.py check frozen/c6/cerastes c6`, `GENTAG=1` and `GENTAG=2`]
* Seed 1 (1332 shapes: every pair of single pieces, plus the audit's): 2224 live (shape, name, language) cases, **0 pass**.
* Seed 2 (7000 random pairs of one or two pieces): 7002 live cases, **0 pass**.
* c5 had 8 passes in each set. On c6 [R]: the e01 shape `0'$' '"'` / `'"' '9'9`: `__OPTIMIZE__` `config_macro_read` (C and C++20), `__COUNTER__` `preprocessor_state_change` (C and C++20); e03 `0$'x' '"'` (clang only): `preprocessor_scan_incomplete`, all four cases.
* Verdicts, seed 2: `config_macro_read` 2715 (c5: 2701), `preprocessor_state_change` 3989 (4239), `preprocessor_scan_incomplete` 244 (0: the new tag, the `$`/high-byte/UCN-after-digit shapes read neither way), and 54 refused by a front-end error (`#18` 38 cases, `#2629` 16), the same 54 as on c5. Those 54 are shapes the natives accept and EDG refuses itself (e.g. `L'` after `'`, `1e+'9`): refused, so not a miss; mention only because they are native-valid programs.
* Seed 1: 930 `config_macro_read`, 1290 `preprocessor_state_change`, 4 `preprocessor_scan_incomplete`.
Limits [I]: pairs of one or two pieces around one name; no three-piece openers, no shapes across lines, no name inside a macro argument, no `_Pragma`/`#embed`; liveness for `__OPTIMIZE__` is "the `-E` output differs at -O0 and -O2".

**e03 (`tests/scalar/negative/config_read_hidden_direct_dollar_number.c`)**: c6 refuses with `preprocessor_scan_incomplete` (generator: all four cases), not `config_macro_read`. Per your message, its `expect:` line is corrected after the runner's first run (reason in its header, question 160); `tests/` is not edited now (snapshot C).
Waiting for your word for the single runner (files.txt + the ten A2 pins + `config_read_paste_gate_comment_reach.c`).
