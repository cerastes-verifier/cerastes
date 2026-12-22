// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 Consequences, question 729: the owner is not escaped: an element of an array member of its `static` structure goes to declared-only functions
#include <cerastes.h>
#include <stddef.h>

struct state
{
  int a;
  int arr[4];
};

void init_int(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

static int api(void)
{
  static struct state st;
  init_int(&st.arr[1]);
  return st.a < 0;
}

int main(void)
{
  return api();
}
