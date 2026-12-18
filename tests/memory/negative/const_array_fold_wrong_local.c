// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_fold.c
// Pins: the folded read of a local const array is 3: claimed 2 fails the postcondition (the local registers its cells only from a static initializer)
// Pre-registered from record 0075 items 11 (a) and (f) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int from_local(void)
    CERASTES_ENSURES(r, r == 2)
{
  const int a[3] = {1, 2, 3};
  return a[2];  // <- here
}

int main(void)
{
  int x = from_local();
  (void)x;
  return 0;
}
