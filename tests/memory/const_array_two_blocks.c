// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two const arrays read in one function and checked in main: two read-only blocks are distinct unique constants (their cells never alias)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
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
  CERASTES_CHECK(A[0] == 1 && B[0] == 7);
  CERASTES_CHECK(A[0] != B[0]);
  CERASTES_CHECK(8 <= v && v <= 12);
  (void)v;
  return 0;
}
