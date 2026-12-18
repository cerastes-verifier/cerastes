// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_array_global_string.c
// Pins: S[1] of "hello" is 'e' (101): claimed 'a' fails the check
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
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

static const char S[] = "hello";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

int main(void)
{
  size_t a = s_len();
  char c = S[1];
  CERASTES_CHECK(c == 'a');  // <- here
  (void)a;
  return (int)(c - c);
}
