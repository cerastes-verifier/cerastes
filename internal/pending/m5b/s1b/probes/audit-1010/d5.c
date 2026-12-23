#include <cerastes.h>
struct pt { int x; };
int touch_i(struct pt *p);
int touch_j(struct pt *p);
int f1(void) { struct pt a; a.x = 1; int r = _Generic(a.x, int: touch_i, default: touch_j)(&a); CERASTES_CHECK(a.x == 1); return r; }
int f2(void) { struct pt a; a.x = 1; int r = ({ touch_i(&a); }); CERASTES_CHECK(a.x == 1); return r; }
int f3(int x) { struct pt a; a.x = 1; int r = (x ? touch_i : touch_j)(&a); CERASTES_CHECK(a.x == 1); return r; }
int f4(void) { struct pt a; a.x = 1; int r = (*touch_i)(&a); CERASTES_CHECK(a.x == 1); return r; }
int f5(void) { struct pt a; a.x = 1; int r = (&touch_i)(&a); CERASTES_CHECK(a.x == 1); return r; }
int f6(void) { struct pt a; a.x = 1; int r = __builtin_choose_expr(1, touch_i(&a), 0); CERASTES_CHECK(a.x == 1); return r; }
int f7(void) { struct pt a; a.x = 1; int r = (touch_i)(&a); CERASTES_CHECK(a.x == 1); return r; }
static inline int wrap(struct pt *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { return touch_i(p); }
int f8(void) { struct pt a; a.x = 1; int r = wrap(&a); return r; }
