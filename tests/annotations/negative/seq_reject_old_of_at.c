// expect: rejected cerastes-spec_call_in_code @ L11
// expect: rejected cerastes-spec_call_in_code @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 items 2 and 3 (audit A note 8, N8): `cerastes_old(cerastes_seq_at(...))` is refused (a sequence under `old` is M8); today the tags are the pointer conversion and the `const void *` type, both at the clause
// Pre-registered from audit A (N8, p/b3_lvalue_old.c), before any run: the tags are what the audit measured (or, for the SF1 and SF2 twins, what the fix is meant to give: the first run after it may correct a tag or a count by hand, question 160) ; corrected after its first run (question 160, test-mutator report 12): the run printed two `spec_call_in_code` at the clause in both modes (the routines `cerastes_seq_at_` and `cerastes_seq_new_` under `old`), not the audit's `unsupported_expression` and `unsupported_type`: the A2 front-end fix (SF1) reports them first; still refused, fail closed
#include <cerastes.h>
#include <stddef.h>

int u1(int k)
    CERASTES_ENSURES(r, r == cerastes_old(cerastes_seq_at(cerastes_seq_of(int, 1, 2), 0)))  // <- here
{
  (void)k;
  return 1;
}
