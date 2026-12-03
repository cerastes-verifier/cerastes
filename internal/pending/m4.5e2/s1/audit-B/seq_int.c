// audit B probe: the integer analogues of seq.c's s1 to s3
#include <cerastes.h>

int bumpi(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && r == 0);

int i1_compound_with_step(void)
{
  int i = 0;
  i += (i++, 1);
  return i;
}

int i2_call_beside_cell(void)
{
  int x = 1;
  int *p = &x;
  *p += bumpi(p);
  return x;
}

int i3_taken_call(void)
{
  int x = 1;
  x += bumpi(&x);
  return x;
}
