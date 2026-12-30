// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop clause `owns(*c)` over a local with a `const` member (question 1546; was negative/const_mem_loop_owns_local.c)
// Retired by the plan's rule: it verified in every mode it lists on the first build that has the form (record 0078 item 10, clarified in session 6)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    i++;
  }
  return 0;
}
