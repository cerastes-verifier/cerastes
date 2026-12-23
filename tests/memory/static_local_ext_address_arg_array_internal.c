// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 Consequences, question 729: the owner is not escaped: an element and a whole array of its `static` array go to declared-only functions
#include <cerastes.h>
#include <stddef.h>

void init_int(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

void fill(int* p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));

static int api(void)
{
  static int arr[4];
  init_int(&arr[2]);
  fill(arr, 4);
  return arr[0] < 0;
}

int main(void)
{
  return api();
}
