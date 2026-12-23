#include <cerastes.h>
struct pt { int x; };
int touch_i(struct pt *p);
int use(int v) CERASTES_ENSURES(1);
int f1(void) { struct pt a; a.x = 1; CERASTES_DECREASES(0) while (touch_i(&a)) { break; } CERASTES_CHECK(a.x == 1); return 0; }
int f2(int x) { struct pt a; a.x = 1; if (x && touch_i(&a)) { x = 0; } CERASTES_CHECK(a.x == 1); return x; }
int f3(int x) { struct pt a; a.x = 1; int r = x ? touch_i(&a) : 0; CERASTES_CHECK(a.x == 1); return r; }
int f4(void) { struct pt a; a.x = 1; int arr[2] = {0, 0}; int r = arr[touch_i(&a) & 1]; CERASTES_CHECK(a.x == 1); return r; }
int f5(void) { struct pt a; a.x = 1; int r = use(touch_i(&a)); CERASTES_CHECK(a.x == 1); return r; }
int f6(void) { struct pt a; a.x = 1; struct pt b = { touch_i(&a) }; CERASTES_CHECK(a.x == 1); return b.x; }
int f7(void) { struct pt a; a.x = 1; return touch_i(&a); }
int f8(void) { struct pt a; a.x = 1; (void)touch_i(&a); CERASTES_CHECK(a.x == 1); return 0; }
int f9(void) { struct pt a; a.x = 1; int r = (touch_i(&a), 0); CERASTES_CHECK(a.x == 1); return r; }
int f10(void) { struct pt a; a.x = 1; int arr[2] = { touch_i(&a), 0 }; CERASTES_CHECK(a.x == 1); return arr[0]; }
int f11(void) { struct pt a; a.x = 1; struct pt b; b = (struct pt){ touch_i(&a) }; CERASTES_CHECK(a.x == 1); return b.x; }
int f12(int x) { struct pt a; a.x = 1; switch (touch_i(&a)) { case 0: x = 1; break; default: break; } CERASTES_CHECK(a.x == 1); return x; }
int f13(void) { struct pt a; a.x = 1; int r = 0; r += touch_i(&a); CERASTES_CHECK(a.x == 1); return r; }
int f14(void) { struct pt a; a.x = 1; int i; CERASTES_DECREASES(1 - i) for (i = touch_i(&a); i < 1; i++) { } CERASTES_CHECK(a.x == 1); return 0; }
int f15(void) { struct pt a; a.x = 1; int r = sizeof(int[1 + (touch_i(&a) & 1)]) > 0; CERASTES_CHECK(a.x == 1); return r; }
int f16(void) { struct pt a; a.x = 1; int r = __builtin_expect(touch_i(&a), 0); CERASTES_CHECK(a.x == 1); return r; }
