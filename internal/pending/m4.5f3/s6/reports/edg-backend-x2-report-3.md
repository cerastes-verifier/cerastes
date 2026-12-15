# edg-backend-x2 report 3: frozen/x4 (the two class-specific texts), proofs

2026-12-15 (after the test-mutator's run). Nothing running; nothing committed. build/ equals frozen/x4 (`sha256sum -c` in the frozen directory); I do not rebuild without the orchestrator's word.

## Change (src/backend/encode.cpp only; tag `sequence` unchanged in both) [R]
1. The array of the class (`vtype_object`'s array branch): ``cerastes::seq<int> [2] (an array of the class cerastes::seq<T>: a sequence is a value that stands only as a `pure` function's parameter or result, a lemma's parameter and a ghost local, record 0074 items 3 and 12)`` replaces the C array text (`seq_class_reject_sizeof_array.cpp` L18; seen by `probe.sh`).
2. The folded constant of the class (`expr_node`'s `enk_constant`): "a folded constant of the class cerastes::seq<T> (the front end folded a copy, which the header's declared copy members prevent: M8, record 0074 item 12 (a))". **Not reachable**: no input of the 10710 regenerated programs or my probes produces one (P92b: 0 folded constants with the declared copy members), so the text is read in the code only, not seen in output [I].

## frozen/x4 [R]
cerastes `30a0d0b4...`, cerastes-fe `b0ea4199...`, selftest `c69ccce5...` (unchanged), cerastes-fe.sh `8d3bf804...` (`frozen/x4/SHA256`).

## Proofs
| check | against q1x (the Q1 commit) | against x3 |
|---|---|---|
| `regen_vpr.py -j 6` | 10710 expected, 10710 written, 0 missing (92 s) | |
| `vprdiff.py` | 10605 in both: **10605 identical, 0 differences** (every existing .vpr and .map) | 10708 in both: **10708 identical, 0 differences**; the 2 extra entries are the test-mutator's tests added since x3 |
| VIR self-test | 4441 lowering + 1162 rejection cases, 0 problems; directory identical to q1x's (`diff -rq`: empty) | identical (`diff -rq x3/selftest x4/selftest`: empty) |
| `rejections.py --base q1x` | 3924 runs, 0 MISMATCH; only added tests differ | `x3/rejections.txt` and `x4/rejections.txt`: identical |
| `rejtexts.py` (3924 files) | the same 4 files as x3 (`seq_macro_define_{ghost,lemma}.c`, both modes: the warning "declared at line 334 of cerastes.h", was 239) and no other | **exactly one file differs: `tests/annotations/negative/seq_class_reject_sizeof_array.cpp` c++20 (the array text, item 1 above)**; no other text of any of the 3924 runs changed |
| `cmpwalk.py compare` (base walk) | 3 files differ: `lemma_ensures_at_end.c` (edited since base), `seq_macro_define_{ghost,lemma}.c` (the header-line warning); identical under the frozen base binary, as in x3 | |
| `scripts/format.sh --check` | 124 files conform | |
| `python3 scripts/run_tests.py --check-headers` | **9346 of 9346 headers ok, 0 orphan golden files, 1 skipped** (tests/differential/verifast, as always) | |
Logs: build/m4.5f3/s6/edg-backend-x2/x4-*.log; outputs build/m4.5f3/s6/x4/.

## Correction to report 2
The lemma-local class type is not a deviation (record 0074 item 12: items 15 to 17 hold with the class); the only deviation remains the `bool` element of the element constructor.

Holding; no process running.
