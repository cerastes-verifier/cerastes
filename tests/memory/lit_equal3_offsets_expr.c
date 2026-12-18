// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the same four lends as ONE expression: all four at once while the function holds four occurrences (spelled &"ab\0cd"[n], native-ok; the wrong twin has the `+ n` spelling)
// Pre-registered from record 0075 item 10 (i) (Audit C1's g/y4.c) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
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

size_t f(void)
    CERASTES_ENSURES(r, r == 2 + 0 + 2 + 0)
{
  return my_strlen("ab\0cd") + my_strlen(&"ab\0cd"[2]) + my_strlen(&"ab\0cd"[3]) + my_strlen(&"ab\0cd"[5]);
}
