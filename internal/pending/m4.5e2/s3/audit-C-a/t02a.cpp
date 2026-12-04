// audit C-a item 6: old over a new form, C++ spelling (cerastes::old takes any value): old(p + 1)
#include <cerastes.h>
int *o1(int *p, int n) CERASTES_REQUIRES(cerastes::owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes::owns_range(p, n) && r == cerastes::old(p + 1)) { (void)n; return p + 1; }
