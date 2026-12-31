#include <cerastes.h>
#include <string.h>
#include <stdlib.h>
struct s { const char *n; int k; };
struct cfg { int scale; int step[3]; };
static const int limit = 4;
static const int small[3] = {1, 2, 3};
static const int large[3] = {4, 5, 6};
static const struct cfg cf = {2, {1, 2, 3}};
static const char *gp = "abc"; //R
static const char *const names[] = {"a", "b"}; //R
static const char lits[3][8] = {"ab"}; //R
static const int d3[2][2][2] = {{{1}}}; //R
static const int *const tables[] = {small, large}; //R
static const int *mid = &small[2]; //R
CERASTES_PURE int one(int a) { return a + 1 < 5 ? 1 : 0; }
int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) { return 1; }
void l1(int c) { const char *p = c ? "a" : "b"; } //R
void l2(void) { struct s v = {"abc", 1}; } //R
void l3(void) { const char *a[2] = {"a", "b"}; } //R
void l4(void) { static const char *p = "abc"; } //R
void l5(void) { const unsigned char *p = (const unsigned char *)"abc"; } //R
void l6(const char *p) CERASTES_REQUIRES(cerastes_live(p) && p == "abc") { } //R
void l7(void) { char s[] = ("abc"); } //R
void l8(void) { const char *p = __FILE__; } //R
const int *k1(void) { return &limit; } //R
int k2(const int *q) CERASTES_REQUIRES(cerastes_live(q)) { return q == &limit; } //R
int k3(void) { return *(&limit + 0); } //R
void k4(void) CERASTES_REQUIRES(cf.scale == 2) CERASTES_ENSURES(cerastes_old(cf.scale) == 2) { } //R
void k5(void) CERASTES_REQUIRES(one(cf.scale) == 1) { } //R
void k6(void) { const int *p = small; p = 0; }
int k7(void) { return *(small + 1); } //R
void k8(void) { const int (*p)[3] = &small; } //R
void h1(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p = (int *)malloc(2 * sizeof(int)); free(p); } //R
void h2(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p = (int *)malloc(sizeof(int) * n); free(p); } //R
void h3(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p = (int *)malloc(n * sizeof *p); free(p); } //R
void h4(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p = (int *)malloc(n * 4); free(p); } //R
void h5(int n, int m) CERASTES_REQUIRES(0 < n && n < 9 && 0 < m && m < 9) { int *p = (int *)malloc(n * m * sizeof(int)); free(p); } //R
void h6(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p = (int *)calloc(n, sizeof(int)); free(p); } //R
void h7(int n) CERASTES_REQUIRES(0 < n && n < 9) { struct cfg *p = (struct cfg *)malloc(n * sizeof(struct cfg)); free(p); } //R
void h8(int n, int m) CERASTES_REQUIRES(0 < n && n < 9 && 0 < m && m < 9) { char *p = (char *)malloc(n * m); free(p); } //R
void h9(const char *s) CERASTES_REQUIRES(cerastes_string(s)) { char *p = (char *)malloc(strlen(s) + 1); free(p); } //R
void h10(int n) CERASTES_REQUIRES(0 < n && n < 9) { char *p = (char *)calloc(1, n); free(p); } //R
void h11(void) { free(NULL); } //R
void h12(int *p) CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p)) { int *q = (int *)realloc(p, sizeof(int)); free(q); } //R
void h13(int n) CERASTES_REQUIRES(0 < n && n < 9) { int **p = (int **)malloc(n * sizeof(int *)); free(p); } //R
void h14(int n) CERASTES_REQUIRES(0 < n && n < 9) { bool *p = (bool *)malloc(n * sizeof(bool)); free(p); } //R
void h15(int n) CERASTES_REQUIRES(0 < n && n < 9) { int *p CERASTES_OWNING = (int *)malloc(n * sizeof(int)); free(p); } //R
void s1(const char *s) CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(s, 1)) { } //R
void s2(struct s *t) CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_string(t->n)) { } //R
void s3(const char *s, int c) CERASTES_REQUIRES(c == 0 || cerastes_string(s)) { } //R
void s4(void) { char b[4] = "abc"; CERASTES_CHECK(cerastes_string(b)); } //R
void s5(const char *s, int *t) CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t + cerastes_strlen(s), 1)) { } //R
void s6(const char *s, int k, int *t) CERASTES_REQUIRES(0 <= k && k < 5 && cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + k)) { } //R
void s7(void) { char m[4] = "abc"; char *p = m; p = m; len(p); } //R
