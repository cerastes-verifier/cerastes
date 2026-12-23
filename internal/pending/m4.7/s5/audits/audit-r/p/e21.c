#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int zero(int x) { (void)x; return 0; }
static void fill([[cerastes::ref_to_uninit]] unop *t) CERASTES_REQUIRES(cerastes_owns_range(t, 2)) CERASTES_ENSURES(cerastes_owns_range(t, 2))
{
  t[0] = zero; // t[1] is never written
}
int main(void)
{
  unop t[2];
  fill(t);
  return t[1] != NULL; // wrong: reads an indeterminate value
}
