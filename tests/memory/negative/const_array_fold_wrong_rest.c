// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_fold.c
// Pins: the folded read of a zero-rest cell is 0: claimed 1 fails the postcondition
// Pre-registered from record 0075 item 11 (d) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int Z[4] = {1};

int from_rest(void)
    CERASTES_ENSURES(r, r == 1)
{
  return Z[3];  // <- here
}

int main(void)
{
  int x = from_rest();
  (void)x;
  return 0;
}
