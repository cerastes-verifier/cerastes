# writes the gate-open probes of edg-backend instance 2 (Task 3) into build/m4.5e2/edg/probe20/; not a test, never copied into tests/
import os
d = os.path.join(os.path.dirname(os.path.abspath(__file__)), "probe20")
os.makedirs(d, exist_ok=True)
H = "#include <cerastes.h>\n"
P = {}
P["q06_read_add"] = H + """
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == *(p + 1)) { return p[1]; }
"""
P["q07_old_add"] = H + """
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == cerastes_old(*(p + 1))) { return p[1]; }
"""
P["q08_read_sub"] = H + """
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == *(p - 1)) { return p[1]; }
"""
P["q09_live_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_live(p + 1)) CERASTES_ENSURES(cerastes_live(p)) { (void)p; (void)n; }
"""
P["q10_owns_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_owns(*(p + 1))) CERASTES_ENSURES(cerastes_owns(*(p + 1))) { (void)p; (void)n; }
"""
P["q11_reads_sub"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(n > 2 && cerastes_reads(*(p - 1))) CERASTES_ENSURES(cerastes_reads(*(p - 1))) { (void)p; (void)n; }
"""
P["q12_arrow_add"] = H + """
struct S { int x; int y; };
int f(struct S *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == (p + 1)->x) { return p[1].x; }
"""
P["q13_fn_decreases"] = H + """
int f(int *p, int *q) CERASTES_REQUIRES(p <= q) CERASTES_DECREASES(q - p) { return (int)(q - p); }
"""
P["q14_loop_decreases"] = H + """
void f(int *p, int *q) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) {
  int *r = p;
  CERASTES_INVARIANT(p <= r && r <= q)
  CERASTES_DECREASES(q - r)
  while (r < q) { r++; }
}
"""
P["q15_pure_own_contract"] = H + """
CERASTES_PURE int pf(const int *p, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n) && p < p + 1) { return n; }
"""
P["q16_row_param"] = H + """
void f(int m[][3], int n) CERASTES_REQUIRES(n > 1 && m < m + 1) { (void)m; (void)n; }
"""
P["q16b_row_addr"] = H + """
void f(int m[][3], int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(m, n) && &m[1] == m) { (void)m; (void)n; }
"""
P["q17_global_base"] = H + """
int g[4];
int *f(void) CERASTES_ENSURES(r, r == g + 1) { return g + 1; }
"""
P["q17b_global_addr"] = H + """
int g[4];
int *f(void) CERASTES_ENSURES(r, r == &g[1]) { return &g[1]; }
"""
P["q18_result_base"] = H + """
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r + 1 == p + 2) { return p + 1; }
"""
P["q19_pure_arg"] = H + """
CERASTES_PURE int pf(const int *a, int n) { return n; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && pf(p + 1, n) == n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { return 0; }
"""
P["q20_forall_arg"] = H + """
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { return 0; }
"""
P["q21_cond_arg"] = H + """
CERASTES_PURE int pf(const int *a, int n) { return n; }
int f(int *p, int n, int c) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && pf(c ? p + 1 : p, n) == n) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { return 0; }
"""
P["q24_commuted"] = H + """
int *f(int *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == i + p) { return i + p; }
"""
P["q25_sub_value"] = H + """
int *f(int *p, int n, int i) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= i && i <= n) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p - i) { return p - i; }
"""
P["q26_range_base_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p + 1, n - 1)) CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1)) { (void)p; (void)n; }
"""
P["q27_old_cond"] = H + """
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == (n > 1 ? p + 1 : p)) { return p + 1; }
"""
P["q28_diff_in_index"] = H + """
int f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && q == p + 1 && n > 2) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[q - p]) { return p[1]; }
"""
P["q29_ordering_result"] = H + """
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n) { return p; }
"""
P["q30_check_local"] = H + """
void f(void) {
  int a[3] = {1, 2, 3};
  int *q = &a[0];
  CERASTES_CHECK(q + 1 == &a[1]);
  CERASTES_CHECK(q + 2 - q == 2);
  (void)q;
}
"""
for k, v in P.items():
    open(os.path.join(d, k + ".c"), "w").write(v)
print(len(P), "probes in", d)
P2 = {}
P2["q31_owns_block_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_block(p + 1)) CERASTES_ENSURES(cerastes_live(p)) { (void)p; (void)n; }
"""
P2["q31b_owns_block_addr"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_block(&p[1])) CERASTES_ENSURES(cerastes_live(p)) { (void)p; (void)n; }
"""
P2["q32_inv_owns_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(cerastes_owns_range(p, n)) {
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && q == p + i && cerastes_owns(*(q + 1)))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i++; q++; }
}
"""
P2["q32b_inv_live_add"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2) CERASTES_ENSURES(cerastes_owns_range(p, n)) {
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && q == p + i && cerastes_live(q + 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i++; q++; }
}
"""
P2["q33_count_diff"] = H + """
void f(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, q - p)) CERASTES_ENSURES(cerastes_owns_range(p, q - p)) { (void)p; (void)q; }
"""
P2["q34_cast_int"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && (long)(p + 1) != 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; (void)n; }
"""
P2["q35_cast_ptr"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && (char *)(p + 1) != 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; (void)n; }
"""
P2["q36_truth"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && (p + 1 != 0)) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; (void)n; }
"""
P2["q37_old_param_add"] = H + """
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1) CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == cerastes_old(p) + 1) { return p + 1; }
"""
P2["q38_marked"] = H + """
void f(int *p, int n) CERASTES_REQUIRES(n > 1 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && p + 1 <= p + n) { (void)p; (void)n; }
"""
for k, v in P2.items():
    open(os.path.join(d, k + ".c"), "w").write(v)
print(len(P2), "more probes")
