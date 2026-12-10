// expect: rejected cerastes-spec_call_in_code @ L19
// expect: rejected cerastes-spec_call_in_code @ L19
// expect: rejected cerastes-spec_call_in_code @ L20
// expect: rejected cerastes-spec_call_in_code @ L20
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 3 (audit A2r should-fix 2, probe r08): the program redeclares all four routines after the header; two header-only uses in code (a `__typeof__` of an `_at` and the array bound of a `sizeof` of a `_take`) are each refused, two errors per line (L14 `cerastes_seq_at_` and `cerastes_seq_new_`, L15 `cerastes_seq_new_` and `cerastes_seq_op_`); C++ accepted both before the fix
// Pre-registered from audit A2r (build/m4.5f3/s1/auditor-report-4.md), before any run: the tags and counts are what the audit measured on frozen/a2 for the refused shapes and what the fix (R4a decides the four routines by name alone) is meant to give for the accepted ones; the first run after the fix may correct a tag or a count by hand with the reason here (question 160)
#include <cerastes.h>
#include <stddef.h>

cerastes_seq_any_ cerastes_seq_new_(int, ...);
cerastes_seq_any_ cerastes_seq_op_(int, ...);
const void* cerastes_seq_at_(cerastes_seq_any_, ...);
__typeof__(sizeof 0) cerastes_seq_len_(cerastes_seq_any_);

int user(int k)
{
  __typeof__(cerastes_seq_at(cerastes_seq_of(long, 1), 0)) v = k;  // <- here
  int a[sizeof(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 1)) / 8] = {k};  // <- here
  return v == k ? a[0] : 0;
}
