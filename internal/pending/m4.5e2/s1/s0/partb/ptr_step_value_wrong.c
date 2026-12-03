// expect: error postcondition @ L38
// expect: error postcondition @ L47
// expect: error postcondition @ L56
// expect: error postcondition @ L65
// expect: error postcondition @ L74
// expect: error postcondition @ L83
// expect: error postcondition @ L92
// expect: error postcondition @ L101
// expect: error postcondition @ L110
// expect: error postcondition @ L120
// expect: error postcondition @ L130
// expect: error postcondition @ L141
// expect: error postcondition @ L151
// expect: error postcondition @ L160
// expect: error postcondition @ L170
// expect: error postcondition @ L180
// expect: error postcondition @ L192
// mode: c23, c++20
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6: each update form promises a wrong value and fails for that reason alone at the return: the six forms on a local (an off-by-one claim), the postfix value claimed as the new pointer's and the prefix value as the old one's, and a wrong claim for each other target (a parameter, through a cell, an address-taken local, a member through a pointer and by name, a global pointer, an element of an array of pointers), *p++ = v and *q++ = *p++ (twins in ptr_step_param.c, ptr_step_cell.c, ptr_step_member.c, ptr_step_global.c, ptr_step_element.c and ptr_step_store.c)
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p;
};

static int garr[3] = {1, 2, 3};
static int *gp = NULL;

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

int param_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[0])
{
  (void)n;
  p++;
  return *p;  // <- here
}

int pp_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  (*pp)++;
  return *q;  // <- here
}

int taken_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  [[maybe_unused]] int **pp = &q;
  q++;
  return *q;  // <- here
}

int ps_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  struct S *ps = &s;
  ps->p++;
  return *s.p;  // <- here
}

int s_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a;
  s.p++;
  return *s.p;  // <- here
}

int global_wrong(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == garr[0])
{
  gp = garr;
  gp++;
  return *gp;  // <- here
}

int element_wrong(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a;
  ps[1]++;
  return *ps[1];  // <- here
}

int fill_wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p[1] == 9 && r == 0)
{
  (void)n;
  *p++ = 1;
  *p++ = 2;
  return 0;  // <- here
}

int copy_wrong(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[2] = {1, 2};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  *q++ = *p++;
  *q++ = *p++;
  return b[0] + b[1];  // <- here
}
