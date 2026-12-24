#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct z { unop_fn *f; }; typedef void v(struct z t);
int use(v *p) { return p != NULL; }
