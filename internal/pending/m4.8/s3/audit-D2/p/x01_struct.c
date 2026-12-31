#include <cerastes.h>
#include <stdio.h>
#include <stdlib.h>
struct point { int x; int y; };
struct line { struct point a; struct point b; };
struct path { struct point v[2]; int n; };
struct row { int n; int a[3]; };
struct outer { struct row r; int k; };
struct eight { int a[8]; };
struct buf25 { int data[24]; int len; };
struct buffer { int data[4]; int len; };
struct holder { int *q; };
struct path gt;
struct point gp;
void take(struct point p) CERASTES_REQUIRES(p.x == p.x) { }
void f1(void) { struct point t; struct point s = {1, 2}; int k = (t = s).x; } //R
int f2(struct eight e) { return e.a[0]; } //R
struct holder f3(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_live(r.q)) { struct holder h = {p}; return h; } //R
struct holder f4(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, cerastes_owns(*r.q)) { struct holder h = {p}; return h; } //R
void f5(void) CERASTES_REQUIRES(cerastes_reads(gt)) { take(gt.v[1]); } //R
void f6(void) CERASTES_REQUIRES(cerastes_owns(gt)) CERASTES_ENSURES(cerastes_owns(gt) && gt.v[1].x == cerastes_old(gt.v[1].x)) { } //R
void f7(void) { struct buf25 *b = (struct buf25 *)calloc(1, sizeof(struct buf25)); free(b); } //R
void f8(struct buffer *p, int n) CERASTES_REQUIRES(0 <= n && n <= 4 && cerastes_owns_range(p->data, n)) { } //R
void f9(void) { struct line l = {1, 2, 3, 4}; } //R
void f10(void) { struct point p = {.y = 1, .x = 2}; } //R
const struct point f11(void) { struct point p = {1, 2}; return p; } //R
void f12(int c) { struct point a = {1, 2}; struct point b = {1, 2}; struct point t; t = c ? a : b; } //R
void f13(void) { const struct point *p = &(const struct point){1, 2}; } //R
void f15(void) { (struct point){1, 2}.x = 3; } //R
void f16(void) { struct point v[2]; v[0] = (struct point){1, 2}; } //R
void f17(void) { struct outer v[2]; v[0].k = 1; } //R
void f18(struct path t) CERASTES_REQUIRES(t.v[1].y == 1) { } //R
void f19(void) { struct in { int x; } s; s.x = 1; } //R
void f20(FILE *f) CERASTES_REQUIRES(cerastes_owns(*f)) { } //R
void f21(void) { struct point v[2]; if (&v[1] == NULL) { return; } } //R
void f22(void) { struct path *p = (struct path *)malloc(sizeof(struct path)); free(p); } //R
void f23(struct point *p) CERASTES_REQUIRES(cerastes_owns(p[1].x)) { } //R
void f24(struct point *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && (p + 1)->x == 1) { } //R
void f25(int *p, int i) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && 0 <= i && i < 2 && cerastes_live(p + i)) { } //R
void f26(int *p) CERASTES_REQUIRES(cerastes_owns(p[0]) && cerastes_owns(p[1])) { } //R
void f27(int *p, int k) CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p - k, 2)) { } //R
void f28(int *p, int k) CERASTES_REQUIRES(0 <= k && cerastes_owns_range(k + p, 2)) { } //R
void f29(int *p) CERASTES_REQUIRES(cerastes_owns_range(p + (1 << 1), 2)) { } //R
void f30(int *p, int n) CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { } //R
void f31(struct buffer *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_reads(*p)) //R
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; } free(p); }
void f32(struct holder *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2) && *p[0].q == 1) { } //R
void f33(int *q, int n) { int i = 0;
  CERASTES_INVARIANT(cerastes_owns_range(q, n)) //R
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
