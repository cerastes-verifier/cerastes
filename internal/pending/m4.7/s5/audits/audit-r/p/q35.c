#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
int main(void)
{
  unop t[3] = {inc, inc};
  CERASTES_CHECK(cerastes_forall(all_set, t, 3)); // wrong: t[2] is the zero rest
  return 0;
}
