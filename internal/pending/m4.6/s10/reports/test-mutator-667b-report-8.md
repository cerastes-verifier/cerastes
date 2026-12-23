# test-mutator-667b report 8: end-to-end must-fail pins for c7's two fixes (Audit A4 S1, invariant 2)

**Outcome: five new tests, one runner on c7 (-j 3): 10 passed, 0 failed** (5 files x 2 modes; `run-c7-new.log`; list `files-new7.txt`). Two files needed a first-run correction (below, reasons in their headers). `--check-headers` 11019 of 11019. No process of mine is running. The report-7 run (86 files, 239 passed) is unchanged; these five make 91 new/changed files.

| file | expectation (as c7 gives it) | audit probe |
|---|---|---|
| `tests/scalar/negative/config_read_command_line_unreadable_body.c` | `rejected cerastes-preprocessor_scan_incomplete @ none`; `verify-options: "-DX=DROP(0$'\"') __OPTIMIZE__"` | A3 q06 + def_a |
| `tests/annotations/negative/pp_counter_command_line_unreadable_body.c` | `... @ none` (`__COUNTER__` channel), `"-DX=DROP(0$'\"') __COUNTER__"` | A3 q06k + def_k |
| `tests/scalar/negative/config_read_unreadable_define_body.c` | `scan_incomplete @ L1` and `@ L9` (main-file `#define X DROP(0$'"') __OPTIMIZE__`): two errors for one cause | A4 n/h1 (main-file form) |
| `tests/scalar/negative/config_read_unreadable_define_body_header.c` (+ `headers/config_unreadable_body.h`) | `scan_incomplete @ tests/scalar/negative/headers/config_unreadable_body.h:L1` and `:L2`: what c7 gives, two errors (the audit's N3), written as such in the header | A4 n/h1_header_body.c |
| `tests/scalar/negative/config_read_command_line_paste_gate_utf8.c` | `config_macro_read @ L10`, `platform: linux`, `"-DY=×__CONCAT(__OPTI, MIZE__)"` with `DROP(Y)` | A4 n/i6 + def_y |

* No `native-ok` anywhere in them (the -D tests: the native compile gets no -D; the two `#define`-only tests: the natives disagree about `0$'"'`, so none is claimed).
* **Corrections after the first run on c7 (question 160, reasons in the headers) [R]:** (a) the main-file `#define` test: I had one error at the `#define` line; c7 gives two (L1: the file's text; the `#define` line): now `@ L1` and `@ L9`. (b) the gate test: A4's own form (`#include XSTR(Y.h)`) cannot run in the harness: the front end stops with a catastrophic `cannot_open_file` on the mangled name (`\u00c3?__OPTIMIZE__.h`), which always fails a test (and the harness's helper lint wants every `.h` in `headers/` included by a visible `#include`); I replaced the use by `DROP(Y)` (a dropped argument), which gives the same refusal. Hand probes with the hook: c6 reaches Viper on this program (the hole), c7 refuses `config_macro_read` at the `DROP(Y)` line [R].
* The twin of the config ones is `config_own_macro_ifdef.c`; of the counter one `pp_counter_in_comment_string.c`.
