// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: three strlen-like calls on three occurrences of "ab" in one function: the holder holds three equal-content occurrences and lends one of them: the lent amount is capped by that occurrence's own group share (item 10 (i))
// Pre-registered from record 0075 item 10 (i) (Audit C1's k/s3.c shape, with a verified strlen) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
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

size_t three(void)
    CERASTES_ENSURES(r, r == 2 + 2 + 2)
{
  size_t a = my_strlen("ab");
  size_t b = my_strlen("ab");
  size_t c = my_strlen("ab");
  return a + b + c;
}
