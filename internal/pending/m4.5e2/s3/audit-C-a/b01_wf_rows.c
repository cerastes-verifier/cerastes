// audit C-a item 4: the null and bound rows of the value forms in f__wf: every function below must FAIL at its contract (null-dereference and/or out-of-bounds)
#include <cerastes.h>
#include <stddef.h>

void no_room(int *p, int *q)                      // L4-5: null + bounds
    CERASTES_REQUIRES(q == p + 100)
{ (void)p; (void)q; }

void nonnull_no_room(int *p, int *q)              // L8-9: bounds
    CERASTES_REQUIRES(p != NULL && q != NULL && q == p + 100)
{ (void)p; (void)q; }

void later_clause(int *p, int *q, int n)          // L12-14: the row comes before the range
    CERASTES_REQUIRES(0 <= n && q == p + n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void later_conjunct(int *p, int *q, int n)        // L18-19
    CERASTES_REQUIRES(0 <= n && q == p + n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void beyond(int *p, int *q, int n)                // L24: p + (n + 1)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && q == p + (n + 1))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void sub_before(int *p, int *q, int n)            // L29: p - 1 may be before the start
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && q == p - 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void neg_add(int *p, int *q, int n)               // L34: p + -1
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && q == p + -1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void sub_neg_beyond(int *p, int *q, int n, int k) // L39: p - k with k possibly very negative
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && k <= 0 && q == p - k)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void unsigned_beyond(int *p, int *q, int n, unsigned u)  // L44: p + u, u unbounded
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && q == p + u)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void int_first(int *p, int *q, int n, int i)      // L49: i + p, i unbounded below
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && i <= n && q == i + p)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void addr_form(int *p, int *q, int n, int i)      // L54: &p[i], i unbounded above
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && q == &p[i])
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void guard_or(int *p, int *q, int n, int i)       // L59: the row of the right operand is under !(left) only
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && (i < 0 || q == p + i))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void order_operand(int *p, int *q, int n)         // L64: the operand p + n + 1 of an ORDERING still has its bound row
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && q <= p + (n + 1))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

void under_not(int *p, int *q, int n)             // L69: under a negation
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && !(q == p + (n + 5)))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)p; (void)q; }

int *ens_unbounded(int *p, int n, int i)          // L74-75: bodiless, i unbounded: the ensures' row
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i);

int *ens_null(int *p)                             // L78: bodiless, p may be null
    CERASTES_ENSURES(r, r == p + 0);

int use_them(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int *a = ens_unbounded(p, n, 100);
  int *b = ens_null(p);
  (void)a; (void)b;
  return 0;
}
