// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a user macro MSG used in three functions (three occurrences of one content), main lends one to my_strlen: main holds every literal, so a program with three equal literals whose main passes one to a string function met the exit 3 on frozen/c1
// Pre-registered from record 0075 item 10 (i) (Audit C1's g/v6.c, in both modes) (Part C1), before any run: verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, so each of these must verify or fail with a mapped error, never exit 3)
#include <cerastes.h>
#include <stddef.h>
#define MSG "hello"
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

size_t a(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

size_t b(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

int main(void)
{
  size_t n = my_strlen(MSG);
  CERASTES_CHECK(n == 5);
  return (int)(a() + b() - n) - 5;
}
