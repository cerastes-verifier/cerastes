// expect: verified
// expect: native-ok
// c-only: C++ refuses a returned structure with a nested `const` member (an older limit, not of this form)
// Pins: a structure that holds such an array as a by-value result
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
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

static struct shelf pass(struct shelf s)
    CERASTES_ENSURES(r, r.n == s.n)
{
  struct shelf t = s;
  CERASTES_CHECK(t.stock[1].id == s.stock[1].id);
  return t;
}

int main(void)
{
  struct shelf s = {{{1, 2}, {3, 4}}, 5};
  struct shelf r = pass(s);
  int k = r.n;
  (void)k;
  CERASTES_CHECK(r.n == 5 && s.stock[1].id == 3);
  return 0;
}
