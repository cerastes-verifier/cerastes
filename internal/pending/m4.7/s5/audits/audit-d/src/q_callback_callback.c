#include <cerastes.h>
#include <stddef.h>

typedef int a_fn(int x) CERASTES_REQUIRES(x > 0);
typedef int hi_fn(a_fn *f) CERASTES_REQUIRES(f != NULL);
int call(hi_fn *h, a_fn *g) CERASTES_REQUIRES(h != NULL && g != NULL) { return h(g); }
int main(void) { return 0; }
