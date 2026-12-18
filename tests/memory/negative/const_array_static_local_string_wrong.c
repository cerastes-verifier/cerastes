// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_array_static_local_string.c
// Pins: the length of the static local's string claimed to be 4: the postcondition fails at the return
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

size_t name_len(void)
    CERASTES_ENSURES(r, r == 4)
{
  static const char NAME[] = "abc";
  return my_strlen(NAME);  // <- here
}

int main(void)
{
  size_t n = name_len();
  (void)n;
  return 0;
}
