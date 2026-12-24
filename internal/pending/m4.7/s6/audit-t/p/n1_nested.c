#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int use(int x) CERASTES_REQUIRES(0 <= x && x < 10) { int y = x + 1; int (*p)(pos_fn **t) = NULL; CERASTES_CHECK(p == NULL); CERASTES_CHECK(y == x + 1); CERASTES_CHECK(y == x); return y; }
