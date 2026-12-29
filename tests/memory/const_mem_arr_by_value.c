// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a by-value parameter and a copy of a structure that holds such an array
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run; a contract cannot name an element of a by-value structure, so the body checks
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

static int of_copy(struct shelf s)
    CERASTES_ENSURES(r, r == s.n)
{
  struct shelf t = s;
  t.stock[0].count = 9;
  CERASTES_CHECK(t.stock[0].id == s.stock[0].id && t.stock[1].id == s.stock[1].id && t.stock[1].count == s.stock[1].count);
  return t.n;
}

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 5};
  int i = of_copy(s);
  (void)i;
  CERASTES_CHECK(i == 5 && s.stock[0].count == 2 && s.stock[0].id == 1);
  return 0;
}
