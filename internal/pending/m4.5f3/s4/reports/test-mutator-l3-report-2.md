# test-mutator-l3 report 2 (M4.5f3 s4, fix round L2, item 4: the run)
Written 2026-12-14 ~16:30 UTC. [R] = output produced this session. Binary: `build/cerastes` sha256 `8f611894...` = `frozen/l2b` (checked against `frozen/l2b/SHA256`) [R].

## Outcome: green after 4 corrections of my own new files; no finding on any existing test
1. `mv_l3.sh` moved 18 tests + 2 headers (`tests/annotations/headers/lemma_own.h`, `lemma_sys_pragma.h`) into `tests/` [R].
2. ONE `run_tests.py -j 5` over 162 files (the 144 Part L files + my 18): **865 passed, 6 failed** [R: `test-mutator-l3/run2.txt`]. All 6 failures were new files of mine; none of the 144 existing Part L files failed (no must-verify failed, no must-fail verified).
3. The 6 failures and the corrections (question 160; reason in each file's `Pre-registered` header line; generator `test-mutator-l3/gen_l3.py`):
   - `lemma_reject_bitint_parameter.c` [c23]: now one error, `cerastes-unsupported_type @ L12` only. On l2 it printed `ghost` as well; l2b removes the stray second error. Expect line changed from `ghost`+`unsupported_type` to `unsupported_type` (the first draft had `ghost` alone; history in the header).
   - `lemma_reject_bitint_local.c` [c23], `lemma_reject_enum_local.c` [c23, c++20], `lemma_reject_local_attribute_alignas.c` [c23, c++20]: the front end also warns on the marked line (`declared_but_not_referenced` for `b`, `c`; `set_but_not_used` for `y`). A `frontend-warning <tag> @ L` line added to each (the grammar of a rejected test's expected warnings); the error is unchanged and every line number moved by one (header line added). The `standard` and `gnu` attribute pins have no warning (the attribute silences it).
   - Re-run of those four files (`-j 4`): 22 passed, 0 failed [R]. The other 14 of my new files passed in the first run.
4. `python3 scripts/test_run_tests.py` (whole, `CERASTES_REQUIRE_E2E=1`, `. build/env.sh`): **Ran 1339 tests in 1005 s, OK (skipped=1)** [R: `test-mutator-l3/selftest.txt`]; this includes `LemmaAnchorTests` (7) and `SequenceHeaderPedanticTests` (6), also green on the final header earlier (sha256 6e1ef3512aed...).
5. `python3 scripts/run_tests.py --check-headers`: **9168 of 9168 headers ok, 0 orphan golden files, 1 skipped** [R].

## Files in tests/ from me this round
`tests/annotations/lemma_own_header.c`, `tests/annotations/headers/lemma_own.h`, `tests/annotations/headers/lemma_sys_pragma.h`, `tests/annotations/negative/lemma_reject_{system_header,local_attribute_standard,local_attribute_gnu,local_attribute_alignas,enum_parameter,enum_local,bitint_parameter,bitint_local,reserved_name,check_address_param,local_own_initializer,local_own_initializer_plain,local_own_initializer_pointer,call_argument_increment,call_argument_increment_in_lemma}.c`, `tests/memory/lemma_owning_field_member.c`, `tests/memory/negative/lemma_owning_field_member_wrong_return.c`; plus `scripts/test_run_tests.py` (class `LemmaAnchorTests`). The earlier 144 files and the two retired pins are as in `test-mutator-l2-report-3.md`.

## Notes
- Note 9 on l2: unchanged (see report 1 addendum); not re-probed on l2b.
- The 12-run cap: the run used `-j 5` (one runner); the self-test ran after it finished; no process of mine is left (checked with `ps`).
- Not committed (the orchestrator commits). State: `test-mutator-l3-state.md`.
