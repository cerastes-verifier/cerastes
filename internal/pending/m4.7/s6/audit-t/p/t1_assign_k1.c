#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
typedef void va_fn(unop_fn **t); typedef void vb_fn(pos_fn **t);
void go(va_fn *a, vb_fn *b) { a = b; }
