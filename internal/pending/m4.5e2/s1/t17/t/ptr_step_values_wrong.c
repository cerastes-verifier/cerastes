// expect: error postcondition @ L40
// expect: error postcondition @ L49
// expect: error postcondition @ L58
// expect: error postcondition @ L67
// expect: error postcondition @ L76
// expect: error postcondition @ L85
// expect: error postcondition @ L95
// expect: error postcondition @ L105
// expect: error postcondition @ L115
// expect: error postcondition @ L125
// expect: error postcondition @ L136
// expect: error postcondition @ L148
// expect: error postcondition @ L158
// expect: error postcondition @ L167
// expect: error postcondition @ L178
// expect: error postcondition @ L188
// expect: error postcondition @ L199
// expect: error postcondition @ L209
// mode: c23, c++20
// twin: tests/memory/ptr_step_values.c
// Pins: 0065 item 6 (audit round B, finding 5 (b)): the twin of ptr_step_values.c, each of the eighteen postconditions one off (r == N + 1 for the value N the positive proves): each function fails its postcondition at its return, in its own error (postcondition at the return line, as the auditor's v_values_wrong.c)
// Pre-registered from the auditor's probe v_values_wrong.c (18 postcondition errors, both modes, build/m4.5e2/audit-B), before any run on the recomposed joined build
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p;
  int k;
};

static int ga[3] = {1, 2, 3};
static int *gp = NULL;

int post_old(void)
    CERASTES_ENSURES(r, r == 13)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = p++;
  return *r * 10 + *p;
}

int pre_new(void)
    CERASTES_ENSURES(r, r == 23)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = ++p;
  return *r * 10 + *p;
}

int dec_post_old(void)
    CERASTES_ENSURES(r, r == 33)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = p--;
  return *r * 10 + *p;
}

int dec_pre_new(void)
    CERASTES_ENSURES(r, r == 23)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = --p;
  return *r * 10 + *p;
}

int add_new(void)
    CERASTES_ENSURES(r, r == 34)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = (p += 2);
  return *r * 10 + *p;
}

int sub_new(void)
    CERASTES_ENSURES(r, r == 12)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = (p -= 2);
  return *r * 10 + *p;
}

int store_post(void)
    CERASTES_ENSURES(r, r == 562)
{
  int a[3] = {0, 0, 0};
  int *p = a;
  *p++ = 5;
  *p++ = 6;
  return a[0] * 100 + a[1] * 10 + (p == &a[2]);
}

int cell_post(void)
    CERASTES_ENSURES(r, r == 13)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = (*pp)++;
  return *r * 10 + *q;
}

int cell_pre(void)
    CERASTES_ENSURES(r, r == 23)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = ++*pp;
  return *r * 10 + *q;
}

int cell_add(void)
    CERASTES_ENSURES(r, r == 34)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = (*pp += 2);
  return *r * 10 + *q;
}

int member_post(void)
    CERASTES_ENSURES(r, r == 13)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.k = 0;
  s.p = a;
  int *r = s.p++;
  return *r * 10 + *s.p;
}

int member_ptr_sub(void)
    CERASTES_ENSURES(r, r == 12)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.k = 0;
  s.p = &a[2];
  struct S *ps = &s;
  int *r = (ps->p -= 2);
  return *r * 10 + *ps->p;
}

int elem_post_side_index(void)
    CERASTES_ENSURES(r, r == 1123)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {&a[0], &a[1]};
  int i = 0;
  int *r = ps[i++]++;
  return *r * 1000 + i * 100 + *ps[0] * 10 + *ps[1];
}

int global_post(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(ga) && ga[0] == 1 && ga[1] == 2)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(ga) && r == 13)
{
  gp = ga;
  int *r = gp++;
  return *r * 10 + *gp;
}

int deref_post_twice(void)
    CERASTES_ENSURES(r, r == 124)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int x = *p++;
  int y = *p++;
  int z = *p++;
  return x * 100 + y * 10 + z + (int)(p - a) - 3;
}

int one_past_back(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  p += 3;
  p--;
  return *p;
}

int unsigned_step(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  unsigned u = 2U;
  p -= u;
  p += u;
  return *p;
}

int bool_step(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  bool b = true;
  p += b;
  return *p;
}
