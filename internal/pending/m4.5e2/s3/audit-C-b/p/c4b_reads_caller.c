// audit C-b item 4: a reads range at an offset: values kept exactly over the interval, nothing lost outside; a partnerless requires: exactly the interval lost
#include <cerastes.h>
int rd(const int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n));
void take(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100);
void taker(const int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100);
int ok_kept(void) { int a[6] = {1, 2, 3, 4, 5, 6}; (void)rd(a, 2, 3); CERASTES_CHECK(a[0] == 1 && a[2] == 3 && a[3] == 4 && a[4] == 5 && a[5] == 6); a[2] = 9; a[4] = 9; return a[2]; }
int w_vac(void) { int a[6] = {1, 2, 3, 4, 5, 6}; (void)rd(a, 2, 3);
  CERASTES_CHECK(0 == 1); /* W L12 */
  return a[0]; }
void ok_taken(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { take(q, 2, 3); q[1] = 1; q[5] = 2; q[0] = q[1] + q[5]; }
void w_taken_first(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { take(q, 2, 3);
  q[2] = 1; /* W L16 */
}
void w_taken_last(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { take(q, 2, 3);
  q[4] = 1; /* W L19 */
}
int w_taken_read(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { take(q, 2, 3);
  return q[3]; /* W L22 */
}
int ok_takenr_read(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && q[3] == 4) { taker(q, 2, 3); q[1] = 1; q[5] = 1; return q[3]; }
void w_takenr_write_first(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { taker(q, 2, 3);
  q[2] = 1; /* W L26: only a read fraction is left */
}
void w_takenr_write_last(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) { taker(q, 2, 3);
  q[4] = 1; /* W L29 */
}
void w_taken_ret(int *q) CERASTES_REQUIRES(cerastes_owns_range(q, 6)) CERASTES_ENSURES(cerastes_owns_range(q, 6)) { take(q, 5, 1);
} /* W L32: returns without owning q[5] */
