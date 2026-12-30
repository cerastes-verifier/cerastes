// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop clause `owns(*p)` over a parameter the function holds by `owns(*p)`, from the half of its `const` member
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
}

int main(void)
{
  struct item a = {7, 0};
  f(&a, 3);
  CERASTES_CHECK(a.id == 7);
  return (a.id == 7) ? 0 : 1;
}
