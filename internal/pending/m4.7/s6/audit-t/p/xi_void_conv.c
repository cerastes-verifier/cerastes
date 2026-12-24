#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t); typedef void w_fn(void *t);
static void lk(void *t) { }
int use(void) { v_fn *v = lk; return v != NULL; }
