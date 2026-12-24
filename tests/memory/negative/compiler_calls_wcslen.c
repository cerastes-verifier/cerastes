// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/compiler_calls_near.c
// Pins: 0076 item 8, question 838: a name of <wchar.h>.  clang at -O2 compiles the loop of `length` to a call of `wcslen`,
// which is bound to the program's definition: the length of three elements is 0, and a clang binary returns 1.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
#endif
unsigned long
wcslen(const int* s)  // <- here
    CERASTES_ENSURES(r, r == 0)
{
  (void)s;
  return 0;
}

unsigned long length(const int* s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4) && s[3] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && r <= 3)
{
  unsigned long n = 0;
  CERASTES_INVARIANT(n <= 3)
  CERASTES_DECREASES(3 - n)
  while (s[n] != 0)
  {
    ++n;
  }
  return n;
}

int main(void)
{
  static int a[4] = {1, 2, 3, 0};
  return length(a) == 3 ? 0 : 1;
}
