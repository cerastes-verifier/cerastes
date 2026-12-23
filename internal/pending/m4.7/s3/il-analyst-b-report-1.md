# il-analyst-b report 1 (M4.7 session 3, step 1: array counts in rule (C)'s type test)

## Outcome
Done, built, not committed. The auditor's probe is refused. Arrays are read as one whenever their elements are, whatever the counts. Refusal only. No decision needed.

## Change (same in the tree and in `c3b/`)
- `src/vir/vir.cpp`, `same_for_output`: dropped `a.count == b.count`; the (C) comment says why (C 6.7.6.2p6, flexible array member). [R] tree and `c3b` vir.cpp are identical.
- `src/viper/selftest_cases75.inc`: new `fnptr_rej_decl_unclear_struct_array_count` (counts 2 and 1, refused). The passing case `fnptr_decl_struct_array_count` asserted the old rule (another count is another type); it is replaced by `fnptr_decl_struct_array_count_name` (counts 2 and 3, other member name, passes). The "at one count" comment is fixed. The tree copy keeps Part B's `fnptr_ct_static_*` cases; `c3b` does not.
- `internal/encoding.md` (both): the (C) sentence now says it.
[R] `c3b` differs from `refs/tmp/m4.7-s3-s736` in these three files only by this change.

## Proofs [R]
- Build clean (0 warnings); `format.sh --check`: 140 files conform. `build/cerastes` sha256 35906ea05ed80372...
- Self-test: "4869 lowering cases ..., 1493 rejection cases checked, 0 problems". Silicon on the new passing case: "finished verification successfully". `lint_viper.py` on it: clean.
- Audit probes, previous binary vs new (hook): `p03r` 3 -> 2 (refused at `static A s`, the 736 message); `p03` (the other direction) 3 -> 2 too; the other 46 identical, output and exit.
- Control (mine, `il-analyst-b/p/control_name.c`: `p03r` with `B`'s array member named `b`): unchanged by the hook, and Silicon says "verified (2 functions; ...)".
- Structure tests (the 100 earlier files plus 23 `static_local_ext_*tagless*` files now in the tree), previous vs new, 240 runs: 4 differences, all in the test-mutator's two new `negative/static_local_ext_reject_tagless_array_count{,_shorter}.c` (c23 and c++20). The old binary lets them through (exit 3); the new one refuses them at L17, their `expect:` line. The 100 earlier files: 0 differences.

## Other pairs checked (against what `struct_info` accepts today)
No other one found.
- Kinds a member can have: integer/enum (read by width, wider than C), `bool`, pointer, one-dimensional fixed array, nested structure. Qualifiers and alignment attributes are not in VIR, so the test reads those as one (refusal side).
- The one kind-crossing pair C has: C23 `enum e : bool` is compatible with `bool`, and the test keeps `bool` apart from integers. [R] It is refused at the enumeration in C23 and C++20 ("underlying type bool (decision 0018 item 2)"), so it is unreachable. If it is ever accepted, (C) needs it.
- [R] A `nullptr_t` member is refused. Function types (audit S1) stay Part C's to carry.
- [I] An incomplete `struct P` of another file matches any `struct P`: two different ones in one unit need two namespaces (audit N4, no action).

## Not run
`run_tests.py` on any test; `scripts/check.sh`. No process of mine is left.
