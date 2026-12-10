# test-mutator report 2 (M4.5f3 session 1): Part A's files written, harness case, README row -- 2026-12-10

Outcome: **73 Part A files written** (not run: nothing reads a sequence before A2/A3); harness self-test case written and
green; tests/README.md row added; all of the orchestrator's decisions applied. No verifier run, no run_tests.py run
(only `--check-headers`), no process left.

Files [R]: `tests/annotations/seq_*.c` (26 positives, `verified` + `native-ok`, both modes);
`tests/annotations/negative/seq_*.c` (35 error twins, 12 `rejected` pins). Generated from specs by
`build/m4.5f3/s1/test-mutator/gen/gen_part_a.py` (+ `specs_a.py`, `specs_b.py`, `specs_c.py`): rerun it to rewrite every file;
the `expect:` line numbers are computed from the marked lines. The list with items and expects: `part-a-tests.md` (the numbering
there is the first draft; the files are the truth: `ls tests/annotations/seq_*.c tests/annotations/negative/seq_*.c`).

Differences from the draft list, and why [R]:
- **General facts are the `ensures` of a bool `pure` function whose body returns the claim** (`ensures(r, r)`), not `return true`: a
  parameter that appears only in a contract is "unused" natively (`-Wextra -Werror`), and a `pure` body is one `return`. So a
  wrong general claim is `postcondition @ the return line`, not `check`; concrete claims (over `_of` and nullary `pure` functions)
  are `check`s in ordinary functions.
- **A `pure` function with no contract that nothing applies in an annotation is not read at all** (0062: "applied in an annotation or
  carries a contract"), so its body would never be checked and its twin would silently pass. Every such function in a file
  has a `use_*` function with a `CERASTES_CHECK` applying it (to `cerastes_seq_empty(int)`), in the positive and the twin alike.
- Three positives needed twins (the harness's invariant 2 check): `seq_char_wrong.c`, `seq_len_as_count_wrong.c`,
  `seq_result_range_not_known.c` (the last is item 4's boundary twin: `head` at most 126 fails, 127 verifies).
- Decision (3), done: `seq_result_range_used.c` (`fill` is recursive, so `head(n) in [-128, 127]` verifies only from `fill`'s implied
  `ensures`; `seq_element_range_param.c` uses the implied `requires`). **Rows redundant by construction** (no user program can violate
  them; killed only by those positives): the implied `requires` of a sequence parameter and the implied `ensures` of a result (a
  bad element is caught at `_of`, item 4/5); the non-negativity of `len` as a measure (Viper's `|s| >= 0`).
- Decision (6): `seq_reject_element_type.c` pins `S(int *)`, `S(double)`, `S(struct P)`, `S(S(int))`, `S(bool)`, `S(enum color)`
  (six `rejected cerastes-sequence`, both modes).
- Item 6's initializer position: Part G (agreed). `cerastes_seq_of(int)` with no element is a macro syntax error (`(1, )`): not
  pinned; **the header should make it a diagnostic of its own or the reader pins nothing there** (edg-backend's call).

Checks I could run [R]: (1) every positive and twin compiles clean with gcc-16, clang-21, g++-16, clang++-21 under `-Wall -Wextra
-Werror -U__CERASTES__`, C23 and C++20, against a **scratch header** = today's `include/cerastes.h` + `cand_b.h`
(`test-mutator/hdr/cerastes.h`); the only natively unclean files are the pins, which are not `native-ok`. (2) `run_tests.py
--check-headers`: 8645 of 8656 ok; the 11 files not ok are exactly the pins that name `cerastes-sequence` ("unknown cerastes
diagnostic ... not in src/backend/diagnostics.def"): they pass once edg-backend adds the tag `sequence` (the 12th pin names
only `spec_call_in_code`). So the tree's `--check-headers` is red until A2's diagnostics.def line; commit these with it.
Not checked: that any of these verifies or fails as registered (that is the run).

Likely question-160 corrections at the first run (each to be listed, with the reason in the header): where a member/global is
reported; one or two errors for a row in a loop invariant or a contract; whether the encoder reports every rejection in the
multi-rejection pin files (else I split them); which operators and casts EDG refuses first (`s + 1`, `s[0]`, `?:` of two function-pointer
types, a pointer-to-sequence cast); whether `len(a)` as the count of `_take`/`_drop` (`seq_len_as_count.c`) is exact or gets a
`conversion` row (item 6 says exact: that test is the pin of it).

Harness (Part D) [R]: `scripts/test_run_tests.py` gains `SequenceHeaderPedanticTests`: `-Wall -Wextra -Wpedantic -Werror` on a probe
that uses every macro of the surface, with gcc and clang, in C23 and C++20, plus the twin (the same command on the probe plus one
pedantic-unclean construct must fail; a canary alone is rejected too) and a probe-names-every-macro check. The probe tests skip while
`SEQUENCE_SURFACE_LANDED = False`; `test_the_flag_follows_the_header` fails the moment `include/cerastes.h` declares
`cerastes_seq_len` and the flag is still False, so the skip cannot outlive A2: **flip the flag in the commit that lands the header**.
Run: `python3 scripts/test_run_tests.py SequenceHeaderPedanticTests` passes now (3 skipped); with the flag True against my
scratch header all 5 pass (4 compiler/language runs each). The full `test_run_tests.py` was not run.
`tests/README.md`: the `annotations/` row (it had none) says what `seq_*` are.

S60 fixtures (section 4): `build/m4.5f3/s1/s60/` still holds working files of the il-analyst (a_*.vpr, neg/), no report: not started.
Next: after record 0074 is filed and the build/runner are named, run Part A once (the 73 files, `-j` within my share of 5).
