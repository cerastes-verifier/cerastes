// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/lit_equal3_macro.c
// Pins: the same program with main's length claimed to be 6 (it is 5)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: check at the marked line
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
  CERASTES_CHECK(n == 6);  // <- here
  return (int)(a() + b() - n) - 5;
}
