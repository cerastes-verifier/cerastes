// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `c == NULL || owns(*c)`: null on entry, moved onto a local later; the guard is false at the entry and true at the back edge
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
  struct item *c = NULL;
  int i = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns(*c)) && (i == 0 ? c == NULL : c == &a) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = &a;
    c->count = i;
    i++;
  }
  CERASTES_CHECK(a.id == 1);
}

int main(void)
{
  f(3);
  return 0;
}
