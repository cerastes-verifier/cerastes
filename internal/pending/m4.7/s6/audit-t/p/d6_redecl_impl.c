#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
typedef int any_fn(int x) CERASTES_ENSURES(r, r >= 0);
static int neg(int x) { return -1; }
typedef int va_fn(any_fn **t); typedef int va_fn(unop_fn **t);
struct o { va_fn *cb; };
static int im(unop_fn **t) { return 0; }
int use(void) { va_fn *v = im; unop_fn *h[1] = {neg}; return v(h); }
