# test-mutator-667b report 1: job 1, the formed-name flips of c5 predicted (no run)

**Outcome: no predicted flip.** No existing test or doc example (9741 `.c`/`.cpp` files under `tests/` and `doc/modules/ROOT/examples/`, plus the
3 `.c` of `third_party/vlibc/src`) that is not already one of this item's own pins or already refused by an earlier check changes verdict under c5's
paste gate. [I] a prediction from a model of the rule (below), not a run; the run on c5 decides.

## Method [R]
Scripts in `$S/test-mutator-667b/`: `paste_macros.py`, `predict.py`, `prefilter.py`; names `names.txt` (the 213 names parsed from
`src/backend/config_macros.cpp`: A 20, B 46, C 4, D 25, E 11, H 107).
1. System macros with a paste (`paste-c.txt` from `union.raw`, C23 table, 13960 macros; `paste-cpp.txt` from `union.x.raw`, C++20 table, 4585 macros):
   26 hold `##` directly in C (18 in C++), 111 reach one through the macros they name (79 in C++). `INT64_MAX` -> `__INT64_C` -> `__INT64_C`'s
   `##`, `INT64_C`, `UINT64_C`, `UINT64_MAX`, `INTMAX_*`, `INT_FAST64_*`, `INT_LEAST64_*`, `__CONCAT`, `__GLIBC_USE`, `_ElfW`, `__f32`, `__f64x`,
   `__f128`, `__REPB_PREFIX`, `iscanonical`, `issignaling`, `iseqsig` (C); the `M_*f32/f64x/f128` math constants, `_LIBCPP_CONCAT*`,
   `_LIBCPP_HIDE_FROM_ABI*`, `_LIBCPP_COMPRESSED_PAIR` (C++). Note `_LIBCPP_HIDE_FROM_ABI` is also a tainted name (names `_LIBCPP_ODR_SIGNATURE`
   -> `_LIBCPP_VERSION`).
2. The gate: a file's gate is open when one of its own `#define` bodies (comments, strings, splices handled by the scan's reader; quoted includes
   followed) holds `##`/`%:%:`, or a `-D` of its header lines does, or the pool's fixpoint reaches a macro of the union table that holds one.
   The fixpoint: reachable = name in the pool, or a concatenation of >= 2 pool tokens (whole runs of `[A-Za-z_0-9]`, parameters of own macros
   included, parameter names of system macros left out); a reached macro adds its body's runs. 9741 files: 58 gates open (`predict-all.txt`).
   The prefilter (the 111/79 paste-reaching names only, `prefilter.txt`) agrees: 8 files reach a system paste (all `tests/annotations/negative/pp_*` or
   `macro_channel_abs_path_*` or this item's own `config_read_command_line_paste_concat.c`).
3. For each gate-open file, each of the 213 listed names and each name tainted in the table (taint fixpoint over the union table, roots the 213) is
   segmented into >= 2 pool tokens (unbounded pieces, DP). Group H is a target here (the briefing says all 213).

## Result [R] (`predict-all.txt`; files with a non-empty formed list, 15 of 58)
* This item's own pins (expected refused, as written): `tests/scalar/config_paste_one_letter_names.c` (`linux`, `unix`: the limit pin of job 2),
  `tests/scalar/negative/config_read_paste_{defined,defined_operator_linux,defined_operator_undefined,linux_if,three_levels,undefined,unix_code,unix_if,va_opt}.c`,
  `config_read_command_line_paste_concat.c` (the formed `__EDG__`; its expectation is `@ none`).
* `tests/memory/lit_has_paste_not_a_file_query.c` and `negative/..._wrong.c`: `__has_c_attribute`/`__has_cpp_attribute` (re-expected in question 673 (a),
  unchanged by c5: own `##` opens the gate in both modes).
* `tests/annotations/negative/pp_has_attr_pragma.cpp`: forms `ffma` (group H) from own tokens `f`, `f`, `m`, `a` (the parameter names of `CAT(a, b)`,
  `X201907L(m)`'s `m`, the function `f`). It expects `rejected cerastes-preprocessor_state_change @ L17`; the configuration check reports last
  and only when nothing else was reported (0011 item 4), so no flip. [I] depends on that ordering as built.
* `tests/annotations/negative/pp_system_abs_path.c`: forms `__bos`, `__clang__`, `fdiv`, `llogb` (the own file redefines glibc's `__CONCAT` family,
  so the gate is open); it expects `rejected cerastes-preprocessor_state_change @ L15/@ L18`: the same, no flip.
* Every other gate-open file (43) forms nothing. In particular the 7 `lit_reject_has_*_pasted*` and `pp_*` files stay as they are.
* Doc examples: no gate open (none holds `##`, none names a paste macro).
* `third_party/vlibc/src` (3 files): no `##`, no gate.

## Why `u`/`n`/`i`/`x` and `f`/`add` are safe once the gate is closed [R]
Tests with those letters and no `##` anywhere and no reached system paste do not appear in `predict-all.txt` (gate closed). Names like `INT64_MAX` are
named by no test as code (one comment in `tests/scalar/mask_or_xor_wide.c`).

## Limits of the prediction [I]
* The table is a union over 260 glibc and 108 libc++ headers: a file that does not include a header counts that header's macros as reachable
  (over-approximation: more gates open than c5 will open; no gate was missed that way). A header outside the 260 or a macro the front end defines
  that the table lacks is not seen.
* The model of the pool follows the 0011 text; c5's own reading of "a concatenation of two or more pool tokens" may differ in detail (pieces,
  number pieces, parameters).
* Run on c5 decides. No `run_tests.py`, no verifier started; nothing running.
