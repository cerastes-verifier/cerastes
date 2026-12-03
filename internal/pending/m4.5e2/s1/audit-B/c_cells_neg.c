// audit B probe: cell targets that must fail (one error each)
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p;
  int k;
};

void n1_null_cell(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && *pp == NULL)
    CERASTES_ENSURES(cerastes_owns(*pp))
{
  (*pp)++;
}

void n2_unowned_cell(int **pp)
    CERASTES_REQUIRES(pp != NULL)
{
  (*pp)++;
}

int n3_dangling(void)
{
  int *q;
  {
    int x = 1;
    q = &x;
  }
  int **pp = &q;
  (*pp)++;
  return 0;
}

int n4_member_beyond(void)
{
  int a[2] = {1, 2};
  struct S s;
  s.k = 0;
  s.p = &a[1];
  s.p += 2;
  return 0;
}

int n5_elem_before(void)
{
  int a[2] = {1, 2};
  int *ps[2] = {&a[0], &a[1]};
  ps[0]--;
  return 0;
}

int n6_taken_beyond(void)
{
  int a[2] = {1, 2};
  int *q = a;
  int **pp = &q;
  (void)pp;
  q += 3;
  return 0;
}

int n7_cell_value_beyond(void)
{
  int a[2] = {1, 2};
  int *q = &a[2];
  int **pp = &q;
  int *r = ++*pp;
  (void)r;
  return 0;
}

int n8_read_one_past_after_post(void)
{
  int a[2] = {1, 2};
  int *q = &a[1];
  q++;
  return *q;
}

void n9_stepped_param_unowned(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p += 2;
  *p = 1;
}

void n10_formal_vs_copy(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 3 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 20)
{
  p++;
}
