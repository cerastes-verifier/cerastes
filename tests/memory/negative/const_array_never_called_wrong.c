// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_never_called.c
// Pins: the never-called holder's wrong postcondition (r <= 6 while K[2] is 7) fails at its return: a function nobody calls is verified
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {5, 6, 7};

int unused_reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 6)
{
  return K[i];  // <- here
}

int main(void)
{
  return 0;
}
