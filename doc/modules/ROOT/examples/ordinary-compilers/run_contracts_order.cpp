// expect: error postcondition @ L14
// run-contracts: 1 ok
// run-contracts: 2 stops post @ L11
// Both postconditions are false; a run reports only the one with no cerastes_old in front of it.
#include <cerastes.h>

// tag::source[]
int take_wrong(int* const stock, const int n)
  CERASTES_REQUIRES(cerastes_owns(*stock) && 0 < n && n <= *stock)
  CERASTES_ENSURES(r, cerastes_owns(*stock) && *stock == cerastes_old(*stock) - n && r > 0)
  CERASTES_ENSURES(r, r == n)
{
  *stock -= n;
  return 0;  // wrong: the result should be n
}
// end::source[]

int main()
{
  int stock = 10;
  take_wrong(&stock, 3);
  return 0;
}
