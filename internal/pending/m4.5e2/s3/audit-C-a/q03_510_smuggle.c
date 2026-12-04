// audit C-a item 7 (question 510): what the peeled original of a folded address constant may hold. One function per form; record each verdict in both modes
#include <cerastes.h>
#include <stddef.h>
int g[8];
int h[4];
int gm[2][3];
struct G { int x; int a[4]; int y; } gs;
long gl[4];
int s01(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != (g + 1) + 1); return 0; }          // L9 nested
int s02(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != &g[1] + 1); return 0; }            // L10
int s03(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != (int *)(g + 1)); return 0; }       // L11 a cast to the same type
// (dropped after the first run: rejected, see out2) int s04(int 
// (dropped after the first run: rejected, see out2) int s05(int 
int s06(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != &gs.x + 1); return 0; }            // L14 a member's address plus one
int s07(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != gs.a + 1); return 0; }             // L15 a global structure's array member
int s08(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != gm[1] + 1); return 0; }            // L16 a row of a global matrix
int s09(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != &h[0] + 5); return 0; }            // L17 another object, out of its bounds: must fail (out-of-bounds)
int s10(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != (i > 3 ? g + 1 : g + 2)); return 0; }  // L18 under ?:
int s11(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != g + sizeof(int)); return 0; }      // L19 an unsigned constant offset
int s12(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q != 1 + g); return 0; }                // L20 integer first
int s13(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && (g + 1 == q) == (q == g + 1)); return 0; }  // L21 both sides  (must FAIL the check: q is g, so both false: equal -> verifies!)  record
// (dropped after the first run: rejected, see out2) int s14(int 
int s15(int i) CERASTES_REQUIRES(0 <= i) { CERASTES_CHECK(0 <= i && g + 1 != h + 1); return 0; }                        // L23 two address constants compared: folded to an integer?
int s16(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && q <= g + 1); return 0; }                // L24 ordering against a folded operand (verifies: q == g)
int s17(int i) CERASTES_REQUIRES(0 <= i) { int *q = h; CERASTES_CHECK(0 <= i && q <= g + 1); return 0; }                // L25 must FAIL (two objects)
int s18(int i) CERASTES_REQUIRES(0 <= i) { int *q = g; CERASTES_CHECK(0 <= i && (g + 3) - q == 3); return 0; }          // L26 difference with a folded operand (verifies)
int s19(int i) CERASTES_REQUIRES(0 <= i) { int *q = h; CERASTES_CHECK(0 <= i && (g + 3) - q != 77); return 0; }         // L27 must FAIL (pointer-comparison)
