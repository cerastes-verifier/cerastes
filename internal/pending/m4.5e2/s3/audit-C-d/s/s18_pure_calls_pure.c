// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
CERASTES_PURE int outer(const struct P *a, int i) { return pick_s(a, i); }
int f(int k) CERASTES_ENSURES(r, r == k) { return k; }
