#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; int z; };
struct U { struct T t; int k; };

CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
void f(const struct T *p, int n) CERASTES_REQUIRES(cerastes_forall(x_pos, p, n)) { (void)p; (void)n; }
void g(const struct T *p, int n) CERASTES_REQUIRES(cerastes_forall(x_pos, p, n) && cerastes_reads_range(p, n)) { (void)p; (void)n; }
