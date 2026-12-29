// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L26
// expect: rejected cerastes-unsupported_annotation @ L27
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L36
// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_annotation @ L45
// expect: rejected cerastes-unsupported_annotation @ L47
// mode: c23, c++20
// twin: tests/memory/const_mem_count_contracts.c
// Pins: a `const` member as the count of `cerastes_forall` (or the argument of a `pure` application) in the `ensures` of a contract without a body that holds the object by `cerastes_owns` of the whole is rejected, and so is one that says nothing of the member; a member that is also said to keep its value (`n1`, `n2`, `n12`) is refused as a quantifier's count; accepted beside them: an object that the function makes (`n9`, record 0012) (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: its program r1.c; its `n12` over an `extern` global (refused for that) is over a defined global here, and `n13` (a function-pointer type, refused for the array member) and `n14` (a quantifier under `!`) are left out: they were refused for other rules (auditor-report-k.md)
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
struct s g = {3, {1, 2, 3, 4}};
void n12(void) CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g.n == cerastes_old(g.n) && cerastes_forall(nonneg, g.items, g.n)); // n12kept
void n15(void) CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(nonneg, g.items, g.n)); // n15
void call12(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { n12(); }
void call15(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { n15(); }
