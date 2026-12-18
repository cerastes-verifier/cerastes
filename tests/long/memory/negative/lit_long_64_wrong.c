// expect: error postcondition @ L28
// mode: c23, c++20
// timeout: 900
// twin: tests/long/memory/lit_long_64.c
// Pins: the last byte of the 64-byte literal is claimed to be 109 where it is 108. LONG TIER with its positive twin (33 to 38 s a run at -j 5)
// Pre-registered from record 0075 items 8 and 18 (Part C1), before any run: postcondition at the marked line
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

int g(void)
    CERASTES_ENSURES(r, r == 109)
{
  size_t n = my_strlen("abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijkl");
  CERASTES_CHECK(n == 64);
  (void)n;
  return "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijkl"[63];  // <- here
}

int f(void)
    CERASTES_ENSURES(r, r == 109)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 109);
  (void)c;
  return 0;
}
