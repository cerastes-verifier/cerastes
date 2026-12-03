// expect: error postcondition @ L21
// expect: error postcondition @ L30
// expect: error postcondition @ L39
// expect: error postcondition @ L48
// expect: error postcondition @ L57
// expect: error postcondition @ L66
// expect: error postcondition @ L75
// expect: error postcondition @ L84
// mode: c23, c++20
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6: each update form on a pointer local promises a wrong value and fails for that reason alone at the return: the four increments and decrements and += and -= (an off-by-one claim), the postfix value claimed as the new pointer's and the prefix value as the old one's; the wrong claims for the other targets are the twins of their own positives (ptr_step_cell_wrong.c, ptr_step_element_wrong.c, ptr_step_global_wrong.c, ptr_step_loop_wrong.c, ptr_step_member_wrong.c, ptr_step_param_wrong.c, ptr_step_store_wrong.c)
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

int inc_post_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q++;
  return *q;  // <- here
}

int inc_pre_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  ++q;
  return *q;  // <- here
}

int dec_post_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  q--;
  return *q;  // <- here
}

int dec_pre_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  --q;
  return *q;  // <- here
}

int add_wrong(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q += 2;
  return *q;  // <- here
}

int sub_wrong(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  q -= 2;
  return *q;  // <- here
}

int post_value_wrong(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int *o = q++;
  return *o + *q;  // <- here
}

int pre_value_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int *o = ++q;
  return *o + *q;  // <- here
}
