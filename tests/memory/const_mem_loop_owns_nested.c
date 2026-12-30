// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure whose member structure has a `const` member, and a loop in a loop under `owns(*c)`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  int n;
};

static void of_nested(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct outer a = {{1, 0}, 0};
  struct outer *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->in.count = i;
    c->n = c->in.id;
    i++;
  }
  CERASTES_CHECK(a.in.id == 1);
}

static void of_loops(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= j && j <= n && 0 <= i && i < n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      c->count = j;
      j++;
    }
    i++;
  }
  CERASTES_CHECK(a.id == 1);
}

int main(void)
{
  of_nested(3);
  of_loops(3);
  return 0;
}
