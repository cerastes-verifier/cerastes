# Audit N (M4.8 session 1): the driver's note and the harness that must see it

Snapshot 593fd8621a against 094257e544. Drivers: frozen `n1` (its src/driver and internal/encoding.md are the snapshot's: `git diff` empty) and frozen `base`.
**Verdict: no blocking finding. Commit 2 may go after S1 and S2.** The driver never ends a run with an internal failure in `verified`; the note never gave status 0.

## Blocking
None. No wrong program verifies through the diff (nothing here can give status 0; every probe that is 1 on `n1` is 3 on `base`), no inhale, axiom or Viper change
(`.vpr` and map byte-equal, `n1` against `base`, for all my probe programs).

## Should fix
**S1. `scripts/rejections.py` reads the driver's status and not the note** (evaluate_verify_run, status 1 branch, line 241 and before). Record 0088 item 2c: "Every reader of the
driver's status reads the note too". A `rejected` test whose program now ends with an error and a note is recorded as `<error:overflow>` with the plain mismatch
"verification errors were reported"; with status 3 (base) the same run was a FAILURE and the record was not written. Shown with `own/rej.py`:
status 1 + note -> `failure=None`; status 3 -> `failure='exit status 3 (a tool failure)'`. It is not silent (a mismatch still makes the tool exit 1), but the internal failure is lost.
Mend: `if parsed.internal_notes: res.failure = ...` in the status 1 branch, and one self-test.

**S2. The driver's self-test does not catch two parts of the owner rule** (src/driver/selftest.cpp, test_internal_note). The code is right; the test is not enough:
- *the id of the name:* `c_function_of` returning the name without `__<id>` (report.cpp:73 ff.) passes all checks. Then two C functions of one name (C++ overloads, twice declared
  library functions: 1,195 `.vpr` files of the base's tree hold such a pair) explain each other's internal rows.
- *a row in a Viper function* (line 767): dropping `function` from the heads passes. The test's function stands behind `fnptr_call_3`, which has no owner anyway. No `.vpr` of the tree has a
  function behind an `f_` method today, so only the test is weak.
Mend, tried (`mut/fix.py`, both mutants then killed): append `method f_f__9()`, `{`, `  assert false`, `}`, `function pf_k__10(x: Int): Int`, `  requires true` (lines 43 to 48) and
`refused(user(45)+internal(48))`, `refused(user(9)+internal(45))`, one failure each.

## Notes
- N1. `library_fixture` leaves the rule on (verify_main.cpp passes no hook), and so does `vlibc_source_fixture`; record 2b and encoding.md section 5 say "with a self-test hook" without the exception.
- N2. Two more weak spots, harmless: a tail that is not digits (`f_x__foo`) and a row on the head line itself; no such name and no such row in the tree. In the harness, a list matched by file
  name instead of path survives the self-test (the code matches the path; I ran a copy under another name: refused).
- N3. A note at a line of a user header cannot be listed (`internal-note ... @ inc/h.h:L7` is a header error), so such a test always fails: fail closed.
- N4. `viper_mutate.py` compares a listed note by line, not by message; the harness compares the message, so nothing is lost while both run.
- N5. Session tools under `internal/pending/*/tools` that look at a return code: I read `cmpjoin.py` (compares whole texts), `cerastes_runs.py` (records the status and the output) and `ci/s1/tools/fuzz.py`
  (always runs with the hook `silicon_timeout`, so no note can appear): nothing to do there. About 35 others name a return code and I did not read them; whoever reuses one gives a run with a
  note a class of its own (record 2c).

## Reproduced
1. *Owner rule, whole tree.* The snapshot's report.cpp compiled alone, over the base's kept `.vpr` and maps: 235,406 pairs (one internal row, one user row), an independent oracle in Python:
   116,055 explained, 119,351 not, **0 disagreements** (`own/gen.py`). Not covered by it: two rows on one line (47 pairs left out; the self-test has the case).
2. *Harness on those outputs:* all 116,055 parse as one error and one note, no problem; all 176,234 distinct (file, message) internal rows survive the header form (`own/parse.py`).
3. *The nine tests that list a note,* both modes, clang4 lane: `n1` 18 of 18 pass by the snapshot's `evaluate_verify`; `base` 18 of 18 status 3.
4. *Name probes* (both builds; `p/`, `p2/`, outputs `lane/`): functions `x__wf`, `f__0`, `f_`, `_f`, `wf`, `f__0__wf`, `f_f__0__wf`, `method`; a second function with its own error; CRLF; a `static`
   function in a header; two namespaces with overloads beside them; a lemma: `n1` 1 with the right notes, `base` 3. E14's first form alone and beside E24: 3 on both, standard error equal.
   In every probe `n1`'s stdout without the notes is `base`'s for the first batch (compared by script).
5. *Harness by hand* (`own/harn.py`): a message with ` @ L3`, two notes merged, a note glued to an error or behind a CR, trailing space, status 0, status 3, rejected, stderr, a note before
   the error, beside a `frontend-warning`: each as the record says. A text without the mark passes the harness, as designed; the driver's own line is what guards it, and `n1 --selftest`
   (2319 checks, lane) prints one that the harness reads.
6. *Self-tests weakened:* driver 28 one-line mutants, 20 killed; the 8 survivors: the two of S2; digits check and head line (N2); an empty name and an empty id (no such
   method name); `domain` not a head (no row stands in a domain); an error counted before its reason is checked (no effect: a wrong reason is a failure, which blocks every note). Harness 26, 24 killed (survivors: N2's, and one of the `verified` rule that older classes test and I did not run).
   mutate.py 3 of 3, viper_mutate.py 2 of 2. The brief's four subjects (owner, "every failure", unlisted note, mutate's tool failure) are all caught, but for S2.
7. `--check-headers`: 16756 of 16756; a listed test taken away fails (by its twin).

## Not reached
`mutate.py` and `viper_mutate.py` with a real Silicon on the nine tests; the e2e self-test classes and `RealDriverTests` itself (I ran its content by hand); `--long`; the doc examples; the second
pass (`--stdlib`); templates (refused by the front end), a lambda with a contract, a `pure` function's internal row in a real run (my program was refused; the self-test and item 1 cover it).
