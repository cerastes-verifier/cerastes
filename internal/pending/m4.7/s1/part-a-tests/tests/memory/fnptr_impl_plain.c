// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 5: implementers that need nothing: two of one type, one whose parameter is `const` at the top level, one with a pointer parameter it does not read
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int keep(const int x)
{
  return x;
}

void ignore(int *p)
{
  (void)p;
}

int use(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : keep;
  void (*q)(int *) = ignore;
  q(NULL);
  return p(x);
}
