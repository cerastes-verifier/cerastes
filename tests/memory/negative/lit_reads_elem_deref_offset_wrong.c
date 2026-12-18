// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/lit_reads_elem_deref_offset.c
// Pins: the same program with the check of the result changed to 97 (the result is 98): check at the check
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(*(s + 1)))
    CERASTES_ENSURES(r, cerastes_reads(*(s + 1)) && r == *(s + 1))
{
  return *(s + 1);
}

int h(void)
{
  int v = f("abc");
  CERASTES_CHECK(v == 97);  // <- here
  return v - v;
}
