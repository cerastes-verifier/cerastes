#include <cerastes.h>
#include <stddef.h>
static void fill([[cerastes::ref_to_uninit]] int *t) CERASTES_REQUIRES(cerastes_owns_range(t, 2)) CERASTES_ENSURES(cerastes_owns_range(t, 2))
{
  t[0] = 0; // t[1] is never written
}
int main(void)
{
  int t[2];
  fill(t);
  return t[1] != 0; // wrong: reads an indeterminate value
}
