#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static unop c1 = NULL;
static unop c2 = NULL;
static unop **launder(unop *const *pp)
{
  return pp; // C: warning #120 only; the const of `*pp` is gone
}
int main(void)
{
  unop *const cp = &c1; // a const object
  unop **w = launder(&cp);
  if (w == &cp)
  {
    *w = &c2; // undefined (C23 6.7.4.1p7): writes the const object `cp`; it runs, launder returns its argument
  }
  int bad = (w == &cp) && (cp == &c1);
  CERASTES_CHECK(bad == 0); // holds only if the write to the const object took effect
  return bad;
}
