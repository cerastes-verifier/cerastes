// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/lit_reads_elem_local_offset.c
// Pins: the same with the atom (or the argument) moved one cell past the literal's extent (the terminator is the last cell): the call needs the share of a cell the literal does not have: permission at the call
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: permission at the call
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(s[3]))
    CERASTES_ENSURES(r, cerastes_reads(s[3]) && r == s[3])
{
  return s[3];
}

int h(void)
{
  const char *q = &"abc"[1];
  int v = f(q);  // <- here
  CERASTES_CHECK(v == 0);
  return v - v;
}
