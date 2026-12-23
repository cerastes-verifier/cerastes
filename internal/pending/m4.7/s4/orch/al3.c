#include <cerastes.h>
#include <stddef.h>
typedef int first_fn(int x) CERASTES_REQUIRES(x > 0);
typedef int second_fn(int x) CERASTES_REQUIRES(x < 0);
typedef first_fn alias_fn;
typedef second_fn alias_fn;
int f(alias_fn *p) CERASTES_REQUIRES(p != NULL) { return p(-5); }
