// expect: error permission @ L18
// mode: c23
// c-only: a string literal (const char[] in C++) is not convertible to `char *` there: the program is ill-formed in C++20 (a C-only shape, record 0075 item 10)
// twin: tests/memory/lit_reads_star_param_pointer_local.c
// Pins: a pointer local that holds a literal passed for `cerastes_owns(*s)` (C only: `char *q = "abc"` is ill-formed in C++): the caller holds only a read share of the literal's cells, so the call needs to own what it does not: permission at the call
// Pre-registered from record 0075 item 10 ((k), session 6 pins of the re-read FIX5's issue 2, question 640), before any run: permission at the call (the auditor's probe of the re-read FIX5: `calls 'own', which needs to own '*q', without owning it`)
#include <cerastes.h>
#include <stddef.h>
void own(char *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
}

void h(void)
{
  char *q = "abc";
  own(q);  // <- here
}
