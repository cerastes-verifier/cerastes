#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(int x);
static void st(int x) { }
static int run(void) { static int m = 0; m = 4; v_fn *v = st; v(1); CERASTES_CHECK(m == 4); return m; }
int use(void) { return run(); }
