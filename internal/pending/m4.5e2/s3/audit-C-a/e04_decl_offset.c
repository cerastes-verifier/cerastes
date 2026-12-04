// audit C-a item 9: a bodiless declaration whose contract holds an atom at an offset, with a caller: must be a rejection
#include <cerastes.h>
void e08(int *p, int n);
void e08(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(p + 1, n));   // L4
void e09(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(&p[1], n));       // L5 another offset in the ensures
int caller(void) {
  int a[4] = {0, 0, 0, 0};
  e08(a, 3);
  e09(a, 3);
  return a[0];
}
