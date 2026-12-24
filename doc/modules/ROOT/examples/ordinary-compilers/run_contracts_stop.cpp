// expect: error precondition @ L29
// run-contracts: 1 stops pre @ L15
// run-contracts: 2 stops pre @ L15
// twin: doc/modules/ROOT/examples/ordinary-compilers/run_contracts.cpp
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

// tag::source[]
int main()
{
  int stock = 10;
  // a negative count breaks the precondition of take
  take(&stock, -1);
  return 0;
}
// end::source[]
