#include <cerastes.h>
struct pt { int x; };
int g;
[[cerastes::pure]] int val(int x);
int caller(int x) { int s = 0; CERASTES_INVARIANT(val(x) == 7) for (int i = 0; i < 2; i++) { s += i; } CERASTES_CHECK(val(x) == 7); return s; }
