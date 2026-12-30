#include <cerastes.h>
#include <stdlib.h>
struct S { int x; int y; int a[3]; };
#define LIVE2 CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
int *e0(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, p <= r) { return q; }
long u0(void) { struct S s; int *r = e0(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e1(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, !!(p <= r)) { return q; }
long u1(void) { struct S s; int *r = e1(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e2(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, !(r < p)) { return q; }
long u2(void) { struct S s; int *r = e2(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e3(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, (p <= r) == 1) { return q; }
long u3(void) { struct S s; int *r = e3(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e4(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, r == q && p <= r) { return q; }
long u4(void) { struct S s; int *r = e4(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e5(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, r == q && !!(p <= r)) { return q; }
long u5(void) { struct S s; int *r = e5(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e6(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, r == q && (x == 0 || p <= r)) { return q; }
long u6(void) { struct S s; int *r = e6(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e7(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, (p <= r) ? 1 == 1 : 1 == 0) { return q; }
long u7(void) { struct S s; int *r = e7(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
int *e8(int *p, int *q, int x) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, cerastes_live(r)) CERASTES_ENSURES(r, x != 0 ? p <= r : 1 == 0) { return q; }
long u8(void) { struct S s; int *r = e8(&s.x, &s.y, 1); CERASTES_CHECK(r != NULL); return r - &s.x; }
/* refused: an ordering in the ensures of a function without a body */
/* refused: an ordering in the ensures of a function without a body */
int *tr1(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) CERASTES_ENSURES(r, !(r < p));
long ut1(void) { struct S s; int *r = tr1(&s.x, &s.y); CERASTES_CHECK(r != NULL); return r - &s.x; }
/* refused: an ordering in the ensures of a function without a body */
/* refused: an ordering in the ensures of a function without a body */
long l0(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(p <= q)
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l1(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(!!(p <= q))
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l2(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(!(q < p))
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l3(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(i >= 0 && (i > 5 || p <= q))
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l4(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT((p <= q) == (i >= 0))
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l5(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT(i >= 0 ? p <= q : 1 == 0)
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long l6(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_INVARIANT((p <= q) ? i >= 0 : 1 == 0)
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return q - p; }
long dw0(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_INVARIANT(p <= q) do { } while (0);
  return q - p; }
long dw1(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_INVARIANT(!!(p <= q)) do { } while (0);
  return q - p; }
long dw2(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_INVARIANT(!(q < p)) do { } while (0);
  return q - p; }
long dw3(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_INVARIANT((p <= q) == (1 == 1)) do { } while (0);
  return q - p; }
long k0(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_CHECK(p <= q);
  return q - p; }
long k1(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  if (!(p <= q)) { return 0; }
  return q - p; }
/* refused by the front end: error #3607 */
/* refused by the front end: error #3607 */
/* refused by the front end: error #3607 */
/* refused by the front end: error #3607 */
long dd2(int *p, int *q) LIVE2 CERASTES_REQUIRES(p <= q); long dd2(int *p, int *q) LIVE2 CERASTES_REQUIRES(p <= q) { return q - p; }
void dd2c(void) { struct S s; dd2(&s.x, &s.y); }
long dd3(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)); long dd3(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) { return q - p; }
void dd3c(void) { struct S s; dd3(&s.x, &s.y); }
long dd4(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)); long dd4(int *p, int *q) { return q - p; }
void dd4c(void) { struct S s; dd4(&s.x, &s.y); }
int main(void) { return 0; }
