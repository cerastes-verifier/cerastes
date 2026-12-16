// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/str_call_global.c
// Pins: 0075 item 6 (iii): a global three-element array with no zero is passed as a string
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static char g[3] = {'a', 'b', 'c'};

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

int main(void)
{
  size_t n = my_strlen(g);  // <- here
  (void)n;
  return 0;
}
