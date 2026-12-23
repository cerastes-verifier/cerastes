// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_member_element_internal.c
// Pins: record 0076 Consequences, question 729: an element of an array member of an exported function cannot be passed under `owns` to a declared-only function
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

int api(void)
{
  static struct state st;
  init_int(&st.arr[1]);  // <- here
  return st.a < 0;
}

int main(void)
{
  return api();
}
