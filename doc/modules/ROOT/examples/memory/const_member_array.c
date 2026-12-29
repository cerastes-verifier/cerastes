// expect: verified
// expect: native-ok
// mode: c23, c++20
// An array of structures with a const member: a range of it lent to a function that owns it, and a loop that writes the other member of every element.
// tag::source[]
#include <cerastes.h>

struct item {
  const int id;
  int count;
};

void sell(struct item *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n && p[i].count > 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i].count == cerastes_old(p[i].count) - 1 && p[i].id == cerastes_old(p[i].id))
{
  (void)n;
  p[i].count--;
}

int main(void)
{
  struct item stock[3] = {{10, 0}, {11, 0}, {12, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i <= 1 || stock[1].count == 5))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    stock[i].count = 5;
    i++;
  }
  CERASTES_CHECK(stock[2].id == 12);
  sell(stock, 3, 1);
  CERASTES_CHECK(stock[1].id == 11 && stock[1].count == 4);
  return 0;
}
// end::source[]
