// audit C-a item 7 (question 510): the VALUE read from a folded address constant's original expression: each `ok` function verifies, each marked line must fail (a wrong offset read from the original would flip them)
#include <cerastes.h>
int g[8];
int gm[2][3];
struct G { int x; int a[4]; int y; } gs;
int ok1(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == &g[1] + 1); return 0; }
int ok2(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == (g + 3) - 1); return 0; }
int ok3(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == 1 + g + 1); return 0; }
int ok4(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gm[1][1]; CERASTES_CHECK(0 <= i && r == gm[1] + 1); return 0; }
int ok5(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gs.a[1]; CERASTES_CHECK(0 <= i && r == gs.a + 1); return 0; }
int ok6(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q - (g + 1) == 1 && g + 1 < q && !(q <= g + 1)); return 0; }
int w1(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == &g[1] + 2); return 0; }     // L12 must fail
int w2(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == (g + 3) - 2); return 0; }  // L13 must fail
int w3(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q == 1 + g + 2); return 0; }    // L14 must fail
int w4(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gm[0][1]; CERASTES_CHECK(0 <= i && r == gm[1] + 1); return 0; } // L15 must fail
int w5(int i) CERASTES_REQUIRES(0 <= i) { int *r = &gs.a[2]; CERASTES_CHECK(0 <= i && r == gs.a + 1); return 0; }   // L16 must fail
int w6(int i) CERASTES_REQUIRES(0 <= i) { int *q = g + 2; CERASTES_CHECK(0 <= i && q - (g + 1) == 2); return 0; }  // L17 must fail
