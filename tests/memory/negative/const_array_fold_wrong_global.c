// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_fold.c
// Pins: the folded read of the global is 20: claimed 21 fails the postcondition at the return
// Pre-registered from record 0075 item 11 (d) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {10, 20, 30};

int from_global(void)
    CERASTES_ENSURES(r, r == 21)
{
  return K[1];  // <- here
}

int main(void)
{
  int x = from_global();
  (void)x;
  return 0;
}
