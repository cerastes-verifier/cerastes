// audit B probe (C only): forms that must be rejected
#include <cerastes.h>
#include <stddef.h>

typedef int (*fn_t)(int);

struct V {
  void *v;
  fn_t f;
};

int r1_void_local(void)
{
  int x = 1;
  void *vp = &x;
  vp++;
  return 0;
}

void r2_void_param(void *vp)
{
  vp += 1;
}

void r3_void_cell(void **vpp)
    CERASTES_REQUIRES(cerastes_owns(*vpp))
    CERASTES_ENSURES(cerastes_owns(*vpp))
{
  (*vpp)++;
}

void r4_void_member(struct V *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->v++;
}

void r5_fn_member(struct V *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->f += 1;
}

void r6_fn_param(fn_t f)
{
  f++;
}

int r7_row_local(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int (*r)[3] = m;
  r++;
  return 0;
}

void r8_row_param(int m[][3], int n)
    CERASTES_REQUIRES(n == 2)
{
  m += 1;
}

void r9_row_cell(int (**rr)[3])
    CERASTES_REQUIRES(cerastes_owns(*rr))
    CERASTES_ENSURES(cerastes_owns(*rr))
{
  (*rr)++;
}

int r10_ptr_to_array(void)
{
  int a[3] = {1, 2, 3};
  int (*pa)[3] = &a;
  pa++;
  return 0;
}

void r11_void_ptr_store(void *vp, void **vpp)
    CERASTES_REQUIRES(cerastes_owns(*vpp))
    CERASTES_ENSURES(cerastes_owns(*vpp))
{
  *vpp = vp;
  (*vpp) += 1;
}
