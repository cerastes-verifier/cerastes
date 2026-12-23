#include <cerastes.h>
#include <stddef.h>
static int c1 = 0;
static int c2 = 0;
static int **launder(int *const *pp)
{
  return pp;
}
int main(void)
{
  int *const cp = &c1;
  int **w = launder(&cp);
  if (w == &cp)
  {
    *w = &c2;
  }
  int bad = (w == &cp) && (cp == &c1);
  CERASTES_CHECK(bad == 0);
  return bad;
}
