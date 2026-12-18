// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/lit_reads_elem_subscript.c
// Pins: `cerastes_reads(s[1])` with "" (one cell, the terminator): cell 1 is past the extent: permission at the call
// Pre-registered from record 0075 item 10 (l), session 6 (question 649, the re-read FIX5's issue 1), before any run: permission at the call
#include <cerastes.h>
#include <stddef.h>
int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads(s[1]))
    CERASTES_ENSURES(r, cerastes_reads(s[1]) && r == s[1])
{
  return s[1];
}

int h(void)
{
  int v = f("");  // <- here
  CERASTES_CHECK(v == 0);
  return v - v;
}
