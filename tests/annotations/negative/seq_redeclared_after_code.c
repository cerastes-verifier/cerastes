// expect: rejected cerastes-spec_call_in_code @ L15
// expect: rejected cerastes-spec_call_in_code @ L15
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (audit A2r should-fix 2, probe r02): the program redeclares two of the header's routines AFTER including it; a header-only sequence expression in a `__typeof__` in code is still refused (C++ accepted it before the fix: the redeclaration moved the declaration position the check read; C already refused it): two errors at the line, `cerastes_seq_len_` and `cerastes_seq_new_`
// Pre-registered from audit A2r (build/m4.5f3/s1/auditor-report-4.md), before any run: the tags and counts are what the audit measured on frozen/a2 for the refused shapes and what the fix (R4a decides the four routines by name alone) is meant to give for the accepted ones; the first run after the fix may correct a tag or a count by hand with the reason here (question 160)
#include <cerastes.h>
#include <stddef.h>

cerastes_seq_any_ cerastes_seq_new_(int, ...);
__typeof__(sizeof 0) cerastes_seq_len_(cerastes_seq_any_);

int user(int k)
{
  __typeof__(cerastes_seq_len(cerastes_seq_empty(int))) n = 0U;  // <- here
  return n == 0U ? k : 0;
}
