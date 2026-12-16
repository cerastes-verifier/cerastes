// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/str_call_range_copy_stepped.c
// Pins: 0075 item 6 (iii) and (iv): the twin of str_call_range_copy_stepped.c: the caller claims the length is at most 2 (the zero at index 3 allows 3)
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes, before any run on frozen/b2: check at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t g(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && p[3] == 0)
{
  const char *r = p;
  p++;
  (void)p;
  size_t n = my_strlen(r);
  CERASTES_CHECK(n <= 2);  // <- here
  return n;
}
