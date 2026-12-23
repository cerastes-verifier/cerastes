#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < 100 ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
int main(void)
{
  unop t[2] = {inc, NULL};
  CERASTES_CHECK(cerastes_forall(all_set, t, 1));
  CERASTES_CHECK(all_set(1, t, 2)); // wrong: t[1] is null
  return 0;
}
