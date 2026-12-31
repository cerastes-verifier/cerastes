#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
struct tab { int len; int val[4]; struct tab *next; int *data; struct pt pts[2]; };
struct hdr { int len; };
struct ho { struct hdr *hdr; int n; };
struct ar { int a[2]; int k; };
static const int K[3] = {1, 2, 3};
static const struct pt cp = {1, 2};
int G[4];
CERASTES_PURE bool z(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 0; }
CERASTES_PURE bool zm(int i, const int *a, int n, int m) { return !(0 <= i && i < n) || a[i] == a[m]; }
CERASTES_PURE bool zr(int i, const struct ar *a, int n, int j) { return !(0 <= i && i < n) || a[i].k == 0; }
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n)) { return a[0]; }
CERASTES_PURE int twice(int a) CERASTES_REQUIRES(0 <= a && a < 100) { return a + a; }
void q1(int m[][3]) CERASTES_REQUIRES(cerastes_reads_range(m, 2) && cerastes_forall(z, m[0], 3)) { } //R
void q2(int *p, int k) CERASTES_REQUIRES(0 <= k && k < 5 && cerastes_reads_range(p, 9) && cerastes_forall(z, p + k, 3)) { } //R
void q3(int *p) CERASTES_REQUIRES(cerastes_reads_range(p, 9) && cerastes_forall(z, p - 1, 3)) { } //R
void q4(struct tab *t) CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_reads(*t->next) && cerastes_forall(z, t->next->val, 4)) { } //R
void q5(struct tab *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_forall(z, t[1].val, 4)) { } //R
void q6(struct tab *t) CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(z, t->val + 1, 3)) { } //R
void q7(struct tab *t) CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(z, &t->val[1], 3)) { } //R
void q8(struct tab t) CERASTES_REQUIRES(cerastes_forall(z, t.val, 4)) { } //R
void q9(struct ho *s, int *a) CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->hdr) && s->hdr->len == 2 && cerastes_reads_range(a, 2) && cerastes_forall(z, a, s->hdr->len)) { } //R
void q10(struct tab *t) CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_reads(*t->data) && cerastes_forall(z, t->data, 1)) { } //R
void q11(struct tab *t, int *a) CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 1 && cerastes_reads_range(a, 3) && cerastes_forall(zm, a, 3, t->len)) { } //R
void q12(int *a, int n) CERASTES_REQUIRES(0 <= n && n < 9 && cerastes_reads_range(a, 20) && cerastes_forall(z, a, twice(n))) { } //R
void q13(void) CERASTES_REQUIRES(cerastes_forall(z, K, 3)) { } //R
void q14(int *a) CERASTES_REQUIRES(cp.x == 1 && cerastes_reads_range(a, 3) && cerastes_forall(z, a, cp.x)) { } //R
void q15(void) CERASTES_REQUIRES(cerastes_reads(G) && cerastes_forall(z, &G[1], 3)) { } //R
void q16(int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 9) && first(a - 1, 3) == 0) { } //R
void q17(int *a, int k) CERASTES_REQUIRES(0 <= k && k < 4 && cerastes_reads_range(a, 9) && first(a + k, 3) == 0) { } //R
int q18(int n) CERASTES_REQUIRES(0 <= n && n < 100) CERASTES_DECREASES(twice(n)) { return n == 0 ? 0 : q18(n - 1); } //R
void q19(int *a, int n) CERASTES_REQUIRES(0 <= n && n < 9 && cerastes_reads_range(a, twice(n))) { } //R
void q20(int *a, int n) CERASTES_REQUIRES(0 <= n && n < 9 && cerastes_reads_range(a, 20) && a[twice(n)] == 1) { } //R
void q21(void) CERASTES_REQUIRES(K[0] == 1) CERASTES_ENSURES(cerastes_old(K[0]) == 1) { } //R
void q22(void) CERASTES_REQUIRES(first(K, 3) == 1) { } //R
void q23(int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 3) && !cerastes_forall(z, a, 3)) { } //R
void q24(int *a) CERASTES_REQUIRES(cerastes_reads_range(a, 3) && (cerastes_forall(z, a, 3) ? 1 : 0)) { } //R
int *q25(void) { return (int *)K; } //R
void q26(void) CERASTES_REQUIRES(cerastes_reads(K)) { } //R
int q27(const int *p) CERASTES_REQUIRES(cerastes_live(p)) { return K == p; } //R
void q28(void) CERASTES_REQUIRES(cerastes_reads(G) && cerastes_owns_range(G, 2)) { } //R
