// expect: error permission @ L21
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_equal3_read_range.c
// Pins: three equal occurrences of "ab" held and one passed to a callee that needs WRITE permission on its range (owns_range): the lend is at most half of the holder's own group share of that occurrence, which is below write, so the call fails at the call (the cap is an upper bound; no number of equal occurrences adds up to a write; C only: a literal converts to char * in C, not in C++)
// Pre-registered from record 0075 item 10 (i) (the cap cannot hand out more than the holder has) (Part C1), before any run: permission at the marked line (the call)
#include <cerastes.h>
#include <stddef.h>
void put(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 'x';
}

int use(void)
{
  const char *a = "ab";
  const char *b = "ab";
  int s = a[0] + b[0];
  put("ab", 3);  // <- here
  return s;
}
