// expect: verified
// expect: native-ok
// run-contracts: ok
// Contracts that also run: the program that verifies, and that runs to its end with them on.
// tag::source[]
#include <cerastes.h>

int at_most(const int n, const int most)
  CERASTES_REQUIRES(n >= 0 && most >= 0)
  CERASTES_ENSURES(r, 0 <= r && r <= n && r <= most)
{
  return n < most ? n : most;
}

int take(int* const stock, const int n)
  CERASTES_REQUIRES(cerastes_owns(*stock) && *stock >= 0 && n >= 0)
  CERASTES_ENSURES(r, cerastes_owns(*stock) && *stock >= 0 && 0 <= r && r <= n)
{
  const int got = at_most(n, *stock);
  *stock -= got;
  CERASTES_CHECK(*stock >= 0);
  return got;
}

int main()
{
  int stock = 10;
  const int first = take(&stock, 4);
  const int second = take(&stock, 100);
  return first + second == 10 ? 0 : 1;
}
// end::source[]
