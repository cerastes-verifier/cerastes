// audit C-d item 3; expected: V (an ordinary function: nothing reads it as pure)
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int pick_s(const struct P *a, int i) { (void)a; return i; }
int f(int k) CERASTES_ENSURES(r, r == k) { return k; }
