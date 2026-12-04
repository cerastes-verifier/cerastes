// audit C-b item 3 (R4, R5): the element read's key: `*(p - 1)` and `*(p + 1)` are two keys; the old state and the post state are two ghosts
#include <cerastes.h>
int w_r5(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p + 1) + 1 > -2147483647) /* W L4: overflow: *(p + 1) is not *(p - 1) */
    CERASTES_ENSURES(x, cerastes_reads_range(r, n))
{ (void)p; (void)r; (void)n; return 0; }
int ok_r5(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) < 100 && *(p - 1) > 0 && *(p - 1) + 1 > 1)
    CERASTES_ENSURES(x, cerastes_reads_range(r, n))
{ (void)p; (void)r; (void)n; return 0; }
int w_r4(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && *(p + 1) < 100)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n) && *(p + 1) + 1 > -2147483647) /* W L13: overflow: the post value is not the old one */
{ (void)n; p[1] = 2147483647; return 0; }
int ok_r4(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && *(p + 1) < 100 && *(p + 1) > 0)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n) && cerastes_old(*(p + 1)) + 1 > 1)
{ (void)n; p[1] = 2147483647; return 0; }
int w_sub_neg(int *p, int *r, int n)
    CERASTES_REQUIRES(cerastes_owns_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) == 5)
    CERASTES_ENSURES(x, cerastes_owns_range(r, n) && *(p - 1) == 5)
{ (void)p; (void)n; r[1] = 6; return 0;
} /* W L23: postcondition */
int ok_sub_far(int *p, int *r, int n)
    CERASTES_REQUIRES(cerastes_owns_range(r, n) && 6 <= n && n <= 100 && p == r + 2 && *(p - 1) == 5)
    CERASTES_ENSURES(x, cerastes_owns_range(r, n) && *(p - 1) == 5)
{ (void)p; (void)n; r[3] = 6; return 0; }
int ok_same_ghost(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && p[1] < 100 && p[1] > 0 && *(p + 1) + 1 > 1 && *(1 + p) + 1 > 1)
    CERASTES_ENSURES(x, cerastes_owns_range(p, n))
{ (void)p; (void)n; return 0; }
int w_caller(void) { int a[4] = {1, 2, 3, 4};
  return ok_sub_far(a + 2, a, 4); /* W L34: n == 4 breaks 6 <= n */
}
int rd_sub(const int *p, const int *r, int n)
    CERASTES_REQUIRES(cerastes_reads_range(r, n) && 6 <= n && n <= 100 && p == r + 2)
    CERASTES_ENSURES(x, cerastes_reads_range(r, n) && x == *(p - 1))
{ (void)r; (void)n; return p[-1]; }
int ok_caller(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int x = rd_sub(a + 2, a, 6); CERASTES_CHECK(x == 2); return x; }
int w_caller2(void) { int a[6] = {1, 2, 3, 4, 5, 6}; int x = rd_sub(a + 2, a, 6);
  CERASTES_CHECK(x == 4); /* W L42: *(p - 1) is a[1], not a[3] */
  return x; }
