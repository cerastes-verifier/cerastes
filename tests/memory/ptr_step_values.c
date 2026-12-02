// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6 (audit round B, finding 5 (b)): the VALUE of every update form, as a value and not as a statement: the old pointer of p++ and p--, the new one of ++p, --p, (p += 2) and (p -= 2), *p++ = v twice, a pointer cell through StoreE (the old value of (*pp)++, ++*pp, (*pp += 2)), a member (s.p++, (ps->p -= 2)), an element with a side-effecting index (ps[i++]++), a global pointer (gp++), *p++ three times, a step to one past the end and back, p -= u and p += u with an unsigned u, p += b with a bool b; eighteen functions, each with a postcondition that names the value; the twin is tests/memory/negative/ptr_step_values_wrong.c (each postcondition one off)
// Pre-registered from the auditor's probe v_values.c (verified, both modes, build/m4.5e2/audit-B), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p;
  int k;
};

static int ga[3] = {1, 2, 3};
static int *gp = NULL;

int post_old(void)
    CERASTES_ENSURES(r, r == 12)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = p++;
  return *r * 10 + *p;
}

int pre_new(void)
    CERASTES_ENSURES(r, r == 22)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = ++p;
  return *r * 10 + *p;
}

int dec_post_old(void)
    CERASTES_ENSURES(r, r == 32)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = p--;
  return *r * 10 + *p;
}

int dec_pre_new(void)
    CERASTES_ENSURES(r, r == 22)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = --p;
  return *r * 10 + *p;
}

int add_new(void)
    CERASTES_ENSURES(r, r == 33)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int *r = (p += 2);
  return *r * 10 + *p;
}

int sub_new(void)
    CERASTES_ENSURES(r, r == 11)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  int *r = (p -= 2);
  return *r * 10 + *p;
}

int store_post(void)
    CERASTES_ENSURES(r, r == 561)
{
  int a[3] = {0, 0, 0};
  int *p = a;
  *p++ = 5;
  *p++ = 6;
  return a[0] * 100 + a[1] * 10 + (p == &a[2]);
}

int cell_post(void)
    CERASTES_ENSURES(r, r == 12)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = (*pp)++;
  return *r * 10 + *q;
}

int cell_pre(void)
    CERASTES_ENSURES(r, r == 22)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = ++*pp;
  return *r * 10 + *q;
}

int cell_add(void)
    CERASTES_ENSURES(r, r == 33)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  int *r = (*pp += 2);
  return *r * 10 + *q;
}

int member_post(void)
    CERASTES_ENSURES(r, r == 12)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.k = 0;
  s.p = a;
  int *r = s.p++;
  return *r * 10 + *s.p;
}

int member_ptr_sub(void)
    CERASTES_ENSURES(r, r == 11)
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
    CERASTES_ENSURES(r, r == 1122)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {&a[0], &a[1]};
  int i = 0;
  int *r = ps[i++]++;
  return *r * 1000 + i * 100 + *ps[0] * 10 + *ps[1];
}

int global_post(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(ga) && ga[0] == 1 && ga[1] == 2)
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(ga) && r == 12)
{
  gp = ga;
  int *r = gp++;
  return *r * 10 + *gp;
}

int deref_post_twice(void)
    CERASTES_ENSURES(r, r == 123)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int x = *p++;
  int y = *p++;
  int z = *p++;
  return x * 100 + y * 10 + z + (int)(p - a) - 3;
}

int one_past_back(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  p += 3;
  p--;
  return *p;
}

int unsigned_step(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *p = &a[2];
  unsigned u = 2U;
  p -= u;
  p += u;
  return *p;
}

int bool_step(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  bool b = true;
  p += b;
  return *p;
}
