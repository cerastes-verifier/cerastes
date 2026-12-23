#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int zero(int x) { (void)x; return 0; }
struct ops { unop tab[2]; };
static void fill([[cerastes::ref_to_uninit]] struct ops *o) CERASTES_REQUIRES(cerastes_owns(*o)) CERASTES_ENSURES(cerastes_owns(*o))
{
  o->tab[0] = zero; // tab[1] is never written
}
int main(void)
{
  struct ops o;
  fill(&o);
  return o.tab[1] != NULL; // wrong
}
