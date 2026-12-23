#include <cerastes.h>
struct pt { int x; };
int g;
int f1(void) { struct pt a; struct pt b; a.x = 1; b.x = 2; __builtin_memcpy(&a, &b, sizeof a); CERASTES_CHECK(a.x == 1); return 0; }
int f2(void) { struct pt a; a.x = 1; __builtin_memset(&a, 0, sizeof a); CERASTES_CHECK(a.x == 1); return 0; }
int f3(int x) CERASTES_REQUIRES(x == 1) { if (x == 1) { __builtin_unreachable(); } CERASTES_CHECK(x == 2); return 0; }
int f4(int x) CERASTES_REQUIRES(x == 1) { if (x == 1) { __builtin_trap(); } CERASTES_CHECK(x == 2); return 0; }
int f5(int x) { return __builtin_abs(x); }
