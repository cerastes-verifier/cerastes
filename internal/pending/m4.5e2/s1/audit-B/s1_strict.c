// audit B probe: trap 6 under --strict-init; every function but ok_control should be rejected
#include <cerastes.h>
#include <stddef.h>

void init(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0);

void ok_control(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  init(p);
}

void a_post_value(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *q = p++;
  (void)q;
  p--;
  init(p);
}

void b_pre_value(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *q = ++p;
  (void)q;
  --p;
  init(p);
}

void c_add_zero_value(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *q = (p += 0);
  (void)q;
  init(p);
}

void d_sub_zero_stmt(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p -= 0;
  init(p);
}

void e_void_cast(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p++;
  (void)p--;
  init(p);
}

void f_in_condition(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  if (p++ != NULL) {
    p--;
  }
  init(p);
}

void g_comma(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int k = (p += 0, 0);
  (void)k;
  init(p);
}

void h_store_through(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p++ = 0;
  p--;
  init(p);
}

void i_for_step(int *p CERASTES_REF_TO_UNINIT, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n == 0)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(i == 0)
  CERASTES_DECREASES(1 - i)
  for (; i < n; p++) {
    i++;
  }
  init(p);
}

void j_arg_direct(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  init(p++);
}

int k_marked_local_alias(void)
{
  CERASTES_UNINIT int x;
  CERASTES_REF_TO_UNINIT int *q = &x;
  int **qq = &q;
  (*qq)++;
  (*qq)--;
  init(q);
  return x;
}

int l_marked_local_value(void)
{
  CERASTES_UNINIT int x;
  CERASTES_REF_TO_UNINIT int *q = &x;
  int *r = q++;
  (void)r;
  return 0;
}

int m_marked_local_sub(void)
{
  CERASTES_UNINIT int x[2];
  CERASTES_REF_TO_UNINIT int *q = &x[1];
  q -= 1;
  return 0;
}
