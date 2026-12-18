// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: K as an argument of cerastes_forall (a quantifier over a read-only block) is refused
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected cerastes-unsupported_annotation at the check
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

CERASTES_PURE bool positive(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int main(void)
{
  CERASTES_CHECK(cerastes_forall(positive, K, 3));  // <- here
  return K[0] - 1;
}
