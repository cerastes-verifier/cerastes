// audit B probe: sequencing of updates
#include <cerastes.h>
#include <stddef.h>

int bump(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && r == 0);

int s1_compound_with_step(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  p += (p++, 1);
  return *p;
}

int s2_call_beside_cell(void)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  *pp += bump(pp);
  return 0;
}

int s3_taken_call(void)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q += bump(&q);
  return 0;
}

int s4_read_and_step(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int x = *p + *p++;
  return x;
}

int s5_two_steps(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int x = *p++ + *p++;
  return x;
}

int s6_cmp(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  return p++ == p;
}

int s7_arg(int x, int y);

int s8_call_args(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  return s7_arg(*p++, *p);
}

int s9_two_arrays_ok(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[2] = {1, 2};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  *q++ = *p++;
  *q++ = *p++;
  return b[0] + b[1] - 3;
}

int s10_alias_two(void)
{
  int a[3] = {1, 2, 3};
  int *p = a;
  int **pp = &p;
  int x = *(*pp)++ + *p;
  return x;
}

int s11_member_alias(void)
{
  int a[3] = {1, 2, 3};
  struct { int *p; } s;
  s.p = a;
  int x = *s.p++ + *s.p;
  return x;
}
