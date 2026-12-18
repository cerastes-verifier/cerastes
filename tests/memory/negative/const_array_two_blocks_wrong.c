// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_two_blocks.c
// Pins: the two blocks hold their own values: A[0] == B[0] fails the check
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int A[3] = {1, 2, 3};
static const int B[3] = {7, 8, 9};

int both(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 8 <= r && r <= 12)
{
  return A[i] + B[i];
}

int main(void)
{
  int v = both(1);
  CERASTES_CHECK(A[0] == B[0]);  // <- here
  (void)v;
  return 0;
}
