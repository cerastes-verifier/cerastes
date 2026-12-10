// expect: rejected cerastes-spec_call_in_code @ L18
// expect: rejected cerastes-spec_call_in_code @ L18
// mode: c23
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 3 (audit A2r should-fix 2, probe r01): the program declares the four routines BEFORE including the header (C only: in C++ the earlier declarations clash with the header's linkage, #337); a header-only sequence expression in a `__typeof__` in code is still a use of specification routines in code, whatever the declarations (R4a decides by name alone): two errors at the line, `cerastes_seq_len_` and `cerastes_seq_new_`
// Pre-registered from audit A2r (build/m4.5f3/s1/auditor-report-4.md), before any run: the tags and counts are what the audit measured on frozen/a2 for the refused shapes and what the fix (R4a decides the four routines by name alone) is meant to give for the accepted ones; the first run after the fix may correct a tag or a count by hand with the reason here (question 160)
struct cerastes_seq_tag_;
typedef void (*cerastes_seq_any_)(void);
cerastes_seq_any_ cerastes_seq_new_(int, ...);
cerastes_seq_any_ cerastes_seq_op_(int, ...);
const void* cerastes_seq_at_(cerastes_seq_any_, ...);
__typeof__(sizeof 0) cerastes_seq_len_(cerastes_seq_any_);
#include <cerastes.h>
#include <stddef.h>

int user(int k)
{
  __typeof__(cerastes_seq_len(cerastes_seq_empty(int))) n = 0U;  // <- here
  return n == 0U ? k : 0;
}
