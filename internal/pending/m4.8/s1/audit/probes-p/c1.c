#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
long need0(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(p <= q) { return q - p; }
void call0(void) { struct S s; need0(&s.x, &s.y, 1); }
long need1(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!!(p <= q)) { return q - p; }
void call1(void) { struct S s; need1(&s.x, &s.y, 1); }
long need2(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!(p > q)) { return q - p; }
void call2(void) { struct S s; need2(&s.x, &s.y, 1); }
long need3(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x == 0 || p <= q) { return q - p; }
void call3(void) { struct S s; need3(&s.x, &s.y, 1); }
long need4(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!(x != 0) || p <= q) { return q - p; }
void call4(void) { struct S s; need4(&s.x, &s.y, 1); }
long need5(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x != 0 ? p <= q : q <= p) { return q - p; }
void call5(void) { struct S s; need5(&s.x, &s.y, 1); }
long need6(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) ? 1 == 1 : 1 == 0) { return q - p; }
void call6(void) { struct S s; need6(&s.x, &s.y, 1); }
long need7(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x != 0 ? (x > 1 ? p <= q : 1 == 1) : 1 == 1) { return q - p; }
void call7(void) { struct S s; need7(&s.x, &s.y, 2); }
long need8(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(((p <= q) ? x : 0) != 0) { return q - p; }
void call8(void) { struct S s; need8(&s.x, &s.y, 1); }
long need9(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) == (q >= p)) { return q - p; }
void call9(void) { struct S s; need9(&s.x, &s.y, 1); }
long need10(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) == 1) { return q - p; }
void call10(void) { struct S s; need10(&s.x, &s.y, 1); }
long need11(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) > 0) { return q - p; }
void call11(void) { struct S s; need11(&s.x, &s.y, 1); }
long need12(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) + 0 != 0) { return q - p; }
void call12(void) { struct S s; need12(&s.x, &s.y, 1); }
long need13(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((int)(p <= q)) { return q - p; }
void call13(void) { struct S s; need13(&s.x, &s.y, 1); }
long need14(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((_Bool)(p <= q)) { return q - p; }
void call14(void) { struct S s; need14(&s.x, &s.y, 1); }
long need15(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) && x) { return q - p; }
void call15(void) { struct S s; need15(&s.x, &s.y, 1); }
long need16(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x && (p <= q)) { return q - p; }
void call16(void) { struct S s; need16(&s.x, &s.y, 1); }
long need17(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(((p <= q) & 1) != 0) { return q - p; }
void call17(void) { struct S s; need17(&s.x, &s.y, 1); }
long need18(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) != 0) { return q - p; }
void call18(void) { struct S s; need18(&s.x, &s.y, 1); }
long need19(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(((p <= q))) { return q - p; }
void call19(void) { struct S s; need19(&s.x, &s.y, 1); }
long need20(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!(q < p) && p <= q) { return q - p; }
void call20(void) { struct S s; need20(&s.x, &s.y, 1); }
long need21(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((x == 0 || p <= q) && (x != 0 || !!(p <= q))) { return q - p; }
void call21(void) { struct S s; need21(&s.x, &s.y, 0); }
long need22(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!(!(p <= q) || x == 0)) { return q - p; }
void call22(void) { struct S s; need22(&s.x, &s.y, 1); }
long need23(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(!(x == 0) && (p <= q) == (x == 1)) { return q - p; }
void call23(void) { struct S s; need23(&s.x, &s.y, 1); }
long need24(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((x == 1) == (p <= q)) { return q - p; }
void call24(void) { struct S s; need24(&s.x, &s.y, 1); }
long need25(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x == 1 && ((p <= q) || (q <= p))) { return q - p; }
void call25(void) { struct S s; need25(&s.x, &s.y, 1); }
long need26(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q ? 1 : 0) == 1) { return q - p; }
void call26(void) { struct S s; need26(&s.x, &s.y, 1); }
long need27(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((x ? p <= q : 0) != 0) { return q - p; }
void call27(void) { struct S s; need27(&s.x, &s.y, 1); }
long need28(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES(x != 0 ? (p <= q) != 0 : 1 == 0) { return q - p; }
void call28(void) { struct S s; need28(&s.x, &s.y, 1); }
long need29(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) >= 1) { return q - p; }
void call29(void) { struct S s; need29(&s.x, &s.y, 1); }
long need30(int *p, int *q, int x) CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q)) CERASTES_REQUIRES((p <= q) ? (q >= p) : 1 == 0) { return q - p; }
void call30(void) { struct S s; need30(&s.x, &s.y, 1); }
int main(void) { return 0; }
