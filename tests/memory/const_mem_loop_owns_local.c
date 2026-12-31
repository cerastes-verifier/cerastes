// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop clause `owns(*c)` over a local with a `const` member: the body writes the other member, `id` is known in and after the loop
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n && c->id == 1)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = c->id;
    i++;
  }
  CERASTES_CHECK(a.id == 1);
}

int main(void)
{
  f(3);
  return 0;
}
