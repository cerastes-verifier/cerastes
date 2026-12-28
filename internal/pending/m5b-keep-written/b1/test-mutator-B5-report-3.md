# test-mutator-B5 report 3: the merge commit's tests, drafts in S/drafts/merge/tests/memory/ (nothing written into W or S/merge)
Walk: null_path_written_list.{c,cpp} (9 functions each: element, member array, member of element, enumerator and const-object index, left-out place, two copies,
automatic objects) + negative/null_path_written_list_wrong.{c,cpp} (9 neighbour claims each). kwm-m5 with prover: verified; twins fail at exactly the 9 marked lines.
gcc 16 and clang 21 give the claimed values. The .c file is c-only: in C++ `T[MID].x` of a non-constexpr table is refused (older: enumeration value as an index).
2033: negative/reject_system_index_{walk (element, member of element, compared, member array, copy),folded (returned, named, matrix),member}_wrong.cpp. kwm-m4 with
prover: all three verified (12 units); libc++ binaries give the claims, libstdc++ do not; kwm-m5 (hook) refuses all at the marked lines, unsupported_expression.
Refused although right: negative/reject_const_path_left_out_wrong.cpp (element and member left out) and reject_const_path_element_address_wrong.cpp: two files,
because the member-access refusal of `A[0].u` silences the other two's report in one file. No S15 test repeated.
Headers 15283 ok (merged tree + drafts). Not run: run_tests.py on the merged build (direct `cerastes verify` calls only). Counsel 0 of 3.

## Addendum (re-read E5): four more drafts
scalar/negative/reject_static_assert_system_enumerator.{c,cpp} (file scope and in a function; fail closed, b2); memory/negative/reject_system_index_bound_wrong.cpp
(bound, case label, string element) and reject_system_index_callback.c (b7/b8 shapes; verify on base and dev21). Hook on kwm-m5 and kwm-final: refused at the marked
lines, unsupported_expression. With the prover the programs verify on base (static_assert) and dev21 (the other two). Headers checked on the merged tree + drafts.
