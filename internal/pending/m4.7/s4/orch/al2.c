#include <cerastes.h>
#include <stddef.h>
typedef int first_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
typedef int alias_fn(int x);
typedef first_fn alias_fn;
int f(alias_fn *p) CERASTES_REQUIRES(p != NULL) { return p(-5); }
