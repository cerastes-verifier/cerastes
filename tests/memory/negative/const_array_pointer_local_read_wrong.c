// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_array_pointer_local_read.c
// Pins: the read through the pointer local is K[i]: the postcondition with the bound r <= 3 (off by one: K[2] is 4) fails
// Pre-registered from record 0075 items 6 (iv) and 11 (c) (Part C2), before any run: postcondition at the marked line
// Corrected after its first run (question 160): the first run (edg-backend-c4, Silicon) also reported an overflow of `K[i] + 1` in the ensures, a second error; the ensures now has no arithmetic: one designed error at the return
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {3, 1, 4, 1};

int via_local(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == K[i] && r <= 3)
{
  const int *p = K;
  return p[i];  // <- here
}

int main(void)
{
  int v = via_local(2);
  (void)v;
  return 0;
}
