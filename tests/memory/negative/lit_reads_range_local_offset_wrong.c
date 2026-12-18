// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/lit_reads_range_local_offset.c
// Pins: the same with the check of the value changed to 98 (the value is 99): check at the check
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, Audit 649's test gaps), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s + 1, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(s + 1, 2) && r == s[1])
{
  return s[1];
}

int h(void)
{
  const char *q = &"abc"[1];
  int v = f(q);
  CERASTES_CHECK(v == 98);  // <- here
  return v - v;
}
