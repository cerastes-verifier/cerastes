#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int twice(int k) CERASTES_REQUIRES(0 <= k && k < 100) { return k + k; }
CERASTES_PURE int firstn(const int *a, int n) CERASTES_REQUIRES(0 < n && n <= 4 && cerastes_reads_range(a, 4)) { return a[n - 1]; }
void n1(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n)); // n1
void n2(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n - 1)); // n2
void n3(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_forall(nonneg, p->items, 4)); // n3 silent
void n4(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && twice(p->n) == 6); // n4
void n5(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && firstn(p->items, p->n) == 6); // n5
void n6(struct s *p, struct s *q) CERASTES_REQUIRES(cerastes_owns(*p) && q == p)
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, q->n)); // n6
void n7(struct s *p, const int *a) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, p->n)); // n7
void n8(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->items[0] > 0 ? p->n : 0)); // n8
struct s *n9(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns(*r) && r->n == 4 && cerastes_forall(nonneg, r->items, r->n))); // n9
struct s *n10(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, r == p && cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, r->n)); // n10
extern struct s g;
void n12(void) CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == cerastes_old(g.n) && cerastes_forall(nonneg, g.items, g.n)); // n12
typedef void n13(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n)); // n13
void n14(struct s *p) CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && (!cerastes_forall(nonneg, p->items, p->n) || p->items[0] == 0)); // n14
