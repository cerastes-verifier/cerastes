// audit C-b item 5: an access beside a call in one expression is unsequenced exactly when it may lie inside [k, k + n)
#include <cerastes.h>
int wr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == 0);
int rdr(const int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n) && r == 0);
int ok_below(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return a[1] + wr(a, 2, 3); }
int ok_above(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return a[5] + wr(a, 2, 3); }
int w_first(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return a[2] + wr(a, 2, 3); /* W L12 unsequenced */
}
int w_last(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return a[4] + wr(a, 2, 3); /* W L15 */
}
int w_alias(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int *q = &a[3];
  return *q + wr(a, 2, 3); /* W L18 */
}
int ok_alias(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int *q = &a[5]; return *q + wr(a, 2, 3); }
int w_param(int *q, int i) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && 0 <= i && i < 6 && q[i] == 0) CERASTES_ENSURES(r, cerastes_owns_range(q, 6)) {
  return q[i] + wr(q, 2, 3); /* W L22: i may be inside */
}
int ok_param(int *q, int i) CERASTES_REQUIRES(cerastes_owns_range(q, 6) && 0 <= i && i < 2 && q[i] == 0) CERASTES_ENSURES(r, cerastes_owns_range(q, 6)) {
  return q[i] + wr(q, 2, 3);
}
int w_two_calls(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return wr(a, 0, 3) + wr(a, 2, 3); /* W L28: they share a[2] */
}
int ok_two_calls(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return wr(a, 0, 2) + wr(a, 2, 3); }
int w_two_calls_derived(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return wr(a + 1, 1, 2) + wr(a, 3, 1); /* W L32: a[2..4) and a[3] */
}
int ok_two_calls_derived(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return wr(a + 1, 1, 2) + wr(a, 4, 1); }
int w_write_beside_read(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return (a[3] = 7) + rdr(a, 2, 3); /* W L36 */
}
int ok_write_beside_read(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return (a[1] = 7) + rdr(a, 2, 3); }
int ok_read_beside_read(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return a[3] + rdr(a, 2, 3); }
int w_wr_beside_rd_calls(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return wr(a, 4, 2) + rdr(a, 2, 3); /* W L41: a[4] */
}
