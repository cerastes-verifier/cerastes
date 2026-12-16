// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_chain.c
// Pins: 0075 item 6 (iv): the twin of str_call_pointer_chain.c: the caller claims the length of the string behind a chain of three locals is 4
// Pre-registered from the orchestrator's message after Audit B, before any run on frozen/b2: check at the marked line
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

size_t chain_of_three(void)
{
  char a[8] = "abc";
  const char *p1 = a;
  const char *p2 = p1;
  const char *p3 = p2;
  size_t n = my_strlen(p3);
  CERASTES_CHECK(n == 4);  // <- here
  return n;
}
