// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/const_array_global_string.c
// Pins: the terminator counted: strlen of "hello" claimed to be 6: the postcondition fails at the return
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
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
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen(S);  // <- here
}

int main(void)
{
  size_t a = s_len();
  (void)a;
  return 0;
}
