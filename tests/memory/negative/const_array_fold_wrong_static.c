// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_fold.c
// Pins: the folded read of a static const local is 6: claimed 5 fails the postcondition
// Pre-registered from record 0075 item 11 (d) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int from_static(void)
    CERASTES_ENSURES(r, r == 5)
{
  static const int T[2] = {5, 6};
  return T[1];  // <- here
}

int main(void)
{
  int x = from_static();
  (void)x;
  return 0;
}
