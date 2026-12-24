#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
typedef void va_fn(unop_fn **t);
static void lk(unop_fn **t);
static void lk(pos_fn **t) { }
void go(void) { va_fn *a = lk; }
