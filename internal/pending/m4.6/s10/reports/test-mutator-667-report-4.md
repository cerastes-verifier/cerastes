# test-mutator-667 report 4: the c3 differential's pins (written; nothing run on c3)

Four new files, `--check-headers` green (10995 of 10995):
* `tests/scalar/config_paste_one_letter_names.c` (must-verify, `verified`, `native-ok`, `mode: c23, c++20`, `twin-exempt:` as my other positives): parameters `u`, `n`, locals `i`, `x`, `l`, and its own `#define CAT(a, b) a##b` used on `CAT(1, 0)`; `requires` bounds, `ensures r == u + n + 10`.
* `tests/scalar/negative/config_read_paste_unix_if.c` (`#if CAT(un, ix) > 0`, L8), `config_read_paste_linux_if.c` (`#if CAT(lin, ux) > 0`, L8), `config_read_paste_unix_code.c` (`int k = CAT(un, ix);`, L12): each `rejected cerastes-config_macro_read @ L<the line of the use>`, `mode: c23, c++20; platform: linux`, twin = the positive above; headers say route (c) (the record rooted at the CAT invocation).
Base probe (frozen/base only; not c3): the positive PASSES in both modes with the clang and GCC native-ok compiles; the three must-fail files do not reject on the base (`unix_if` and `linux_if` report their own postcondition error at L17, because `unix`/`linux` expand to 1 under cerastes; `unix_code` verifies): the expected escape. [R: wrap_run_tests on frozen/base, 2026-12-21]
UNSURE: the line of route (c) for the code case is the line of the `CAT` invocation (L12): the record's root. For `#if` the `#if` line.
Waiting for `build/m4.6/s10/frozen/c4/README` and your word; then ONE runner on c4 over the earlier list plus these four.
