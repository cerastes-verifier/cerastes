// audit C-b item 5: the leaf branches: structure accesses beside a call whose range is over structures at an offset; cell-atom calls; element-atom calls
#include <cerastes.h>
struct P { int x; int y; };
int wrs(struct P *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == 0);
int wr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == 0);
int wc(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 0);
int ea(int *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i && i <= 100) CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == 0);
int eas(struct P *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i && i <= 100) CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == 0);
int ok_s_below(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return v[1].y + wrs(v, 2, 3); }
int ok_s_above(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return v[5].x + wrs(v, 2, 3); }
int w_s_first(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return v[2].x + wrs(v, 2, 3); /* W L16 */
}
int w_s_last(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return v[4].y + wrs(v, 2, 3); /* W L19 */
}
int w_s_two(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return wrs(v, 0, 3) + wrs(v, 2, 3); /* W L22 */
}
int ok_s_two(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return wrs(v, 0, 2) + wrs(v, 2, 3); }
int w_s_cellcall(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return wc(&v[4].y) + wrs(v, 2, 3); /* W L26 */
}
int ok_s_cellcall(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return wc(&v[1].y) + wrs(v, 2, 3); }
int w_cellcall(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return wc(&a[4]) + wr(a, 2, 3); /* W L30 */
}
int ok_cellcall(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return wc(&a[5]) + wr(a, 2, 3); }
int w_ea_access(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return a[2] + ea(a, 2); /* W L34 */
}
int ok_ea_access(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return a[1] + ea(a, 2) + a[3]; }
int w_ea_two(void) { int a[6] = {1, 2, 3, 4, 5, 6};
  return ea(a, 2) + ea(a + 1, 1); /* W L38 */
}
int ok_ea_two(void) { int a[6] = {1, 2, 3, 4, 5, 6}; return ea(a, 2) + ea(a, 3); }
int w_eas_access(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return v[2].y + eas(v, 2); /* W L42 */
}
int ok_eas_access(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return v[1].y + eas(v, 2) + v[3].x; }
int w_eas_range(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}};
  return eas(v, 4) + wrs(v, 2, 3); /* W L46 */
}
int ok_eas_range(void) { struct P v[6] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}}; return eas(v, 5) + wrs(v, 2, 3); }
