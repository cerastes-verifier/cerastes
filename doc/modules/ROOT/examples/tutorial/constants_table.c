// expect: verified
// expect: native-ok
// mode: c23, c++20
// A `const` table of static storage: its entries are known in every function that names it, and a contract may name them.
#include <cerastes.h>

// tag::source[]
struct plan {
  int price;
  int seats;
};

static const struct plan plans[3] = {{10, 1}, {25, 5}, {90, 20}};

int price_of(int k)
    CERASTES_REQUIRES(k >= 0 && k < 3)
    CERASTES_ENSURES(r, r == plans[k].price && r >= 10 && r <= 90)
{
  return plans[k].price;
}

int main()
{
  int total = price_of(0) + price_of(2);
  CERASTES_CHECK(total == 100);
  return total == 100 ? 0 : 1;
}
// end::source[]
