// audit C-a: decision 0040 item 2 through the value form: r == p + 0 and r == &p[0] with a const pointee
#include <cerastes.h>
int *unconst(const int *p) CERASTES_REQUIRES(cerastes_reads_range(p, 1)) CERASTES_ENSURES(r, cerastes_reads_range(p, 1) && r == &p[0]);
int f(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 1)) CERASTES_ENSURES(r, cerastes_owns_range(q, 1)) { int *w = unconst(q); return w == q; }
