# T7 report 1: all new tests hold on x9 and j6; nothing verifies wrongly on either; no HEAD `expect:` line changed; nothing committed
**Commit needs, besides `S/t-files-x5.txt` (19 new tests):** three changed/new harness files, because the finding 1 tests need a system header:
`scripts/testdata/system_fixture/include/sysfix_template_namespaces.h` (new), `scripts/test_run_tests.py` (its name added to the pinned header list
and `sysfix_template_` to the scalar prefixes; the list test passes), `tests/README.md` (the header's mention). Pairs (3) are in `S/t-files.txt` (part S).
## Tests (tests/scalar, negative/ for must-fail), all `template_list_*`
- h07a, b, e: `opened_first_{qualified,reopened,directive}`; twins `opened_first` (values 1024) and `_wrong`; `_pair` (h07g).
- C9 (ii): `scoped_enumerators` (file scope and namespace) and `_wrong`; `reject_template_list_{scoped_enumerator,using_enum,using_enumerator}`.
- RX4 finding 1: `system_{unnamed,inline,inline_unnamed}`; twins `system_namespaces` and `_wrong`; `system_unnamed_pair`.
- RX4 finding 2: `using_declarators_{braces,parens}` (parens: `=` in a call only); twins `using_declarators` and `_wrong`; `_pair`.
## Runs (prover, -j 4 or 5, under the runner lock; libc++ = second pass)
- x9, t-files-x + x5: 83 passed, 0 failed; libc++ 31 passed, 23 skipped. j6, all three lists: 139 passed, 0 failed;
  libc++ 43 passed, 1 failed, 51 skipped. The failure was my `system_unnamed_pair` (libc++'s `abs` is noexcept): now tied to libstdc++, rerun green on j6.
- Mutants of the four new positive tests (x9): 38, all killed. `--check-headers`: 16646 ok.
## Must-fail tests before the fix
- base and x7 VERIFY `opened_first_{qualified,reopened,directive}` and `system_{unnamed,inline,inline_unnamed}`, `using_declarators_{braces,parens}`; so do
  x8 and j5 for the last five (RX4's holes). Pairs: base, x7, x8 refuse by the size rule at another line; j5 verifies the two RX4 pairs.
- The three `reject_...` enumerator tests: base verifies them (valid code, refused by the price); x7 refuses them, and also refused `scoped_enumerators` and `_wrong`.
## Note
- A frozen build reads the system fixture of the worktree it was built in (xs-wt, j6-wt), which lacks the new header: I ran on copies of the drivers
  with that path patched to W's (`S/T7/patch.py`, `S/T7/drv-*`), as audit RX4 did. Any other run on x9 or j6 of the `system_*` tests needs the same.
- My first j5 run listed deleted and non-test files of `S/t-files.txt`; `S/T7-run3.sh` filters them. I stopped only my own list run (stopours.sh). Counsel: 0 calls.
