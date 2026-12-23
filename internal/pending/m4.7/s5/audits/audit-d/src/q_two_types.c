#include <cerastes.h>
#include <stddef.h>

typedef int a_fn(int x) CERASTES_REQUIRES(x > 0);
typedef int b_fn(int x) CERASTES_REQUIRES(x > 1);
int call(b_fn *f) CERASTES_REQUIRES(f != NULL) { return f(4); }
int conv(a_fn *g) CERASTES_REQUIRES(g != NULL) { return call(g); }
int main(void) { return 0; }
