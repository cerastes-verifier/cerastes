// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop clause `owns(*c)` over a parameter the function holds by `owns(*p)` (question 1546; was negative/const_mem_loop_owns_param.c)
// Retired by the plan's rule: it verified in every mode it lists on the first build that has the form (record 0078 item 10, clarified in session 6)
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
}
