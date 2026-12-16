// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iv) (edg-backend-b3's chain fix on frozen/b2): a chain of three pointer locals with no write after the copies is rooted at the array; a copy stepped after the copy (r = q; r++) leaves q rooted
// Pre-registered from the orchestrator's message after Audit B, before any run on frozen/b2: verifies (twin: negative/str_call_pointer_chain_wrong_len.c)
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
    CERASTES_ENSURES(r, r == 3)
{
  char a[8] = "abc";
  const char *p1 = a;
  const char *p2 = p1;
  const char *p3 = p2;
  return my_strlen(p3);
}

size_t copy_stepped(void)
    CERASTES_ENSURES(r, r == 3)
{
  char a[8] = "abc";
  const char *q = a;
  const char *r = q;
  r++;
  (void)r;
  return my_strlen(q);
}
