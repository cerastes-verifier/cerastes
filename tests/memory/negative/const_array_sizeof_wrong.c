// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_sizeof.c
// Pins: the element count claimed to be 4 fails the postcondition at the return
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[5] = {1, 2, 3, 4, 5};

int count(void)
    CERASTES_ENSURES(r, r == 4)
{
  return (int)(sizeof K / sizeof K[0]);  // <- here
}

int main(void)
{
  int n = count();
  (void)n;
  return K[0] - 1;
}
