// expect: verified
// expect: native-ok
// mode: c23, c++20
// A pointer global that starts at one const array and is moved to another.
// Derived from tests/memory/const_ptr_init_global.c.
// tag::source[]
#include <cerastes.h>

static const int small[3] = {1, 2, 3};
static const int large[3] = {10, 20, 30};
static const int *current = small;

int second_of_small(void)
    CERASTES_REQUIRES(cerastes_reads(current) && current == small)
    CERASTES_ENSURES(r, cerastes_reads(current) && r == 2)
{
  return current[1];
}

int main(void)
{
  int a = second_of_small();
  const int *next = large;
  current = next;
  int b = current[1];
  CERASTES_CHECK(a == 2 && b == 20);
  return b - a - 18;
}
// end::source[]
