// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a 256-byte literal, ONE occurrence (one LIT block, read through a pointer local p: my_strlen(p) and p[255]) held by g, called by f, called by main: the S61 (b) scale256 shape. The earlier lit_long_256.c (cut after the first C1 run) wrote the literal twice in g (two blocks) and did not finish in 900 s on frozen/c1; this one measured 30 s (c23) and 41 s (c++20) alone on frozen/c1b (orchestrator's addition, test-mutator-c4's report 2)
// Pre-registered from record 0075 items 8 and 18 (S61 (b) s61_b_scale256) (Part C1), before any run: verifies in both modes (the orchestrator: a test if under 120 s)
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
    CERASTES_ENSURES(r, r == 118)
{
  const char *p = "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuv";
  size_t n = my_strlen(p);
  CERASTES_CHECK(n == 256);
  (void)n;
  return p[255];
}

int f(void)
    CERASTES_ENSURES(r, r == 118)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 118);
  (void)c;
  return 0;
}
