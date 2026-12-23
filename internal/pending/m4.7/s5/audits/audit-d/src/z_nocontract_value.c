#include <cerastes.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
int same(int x) { return x; } /* no contract: refused at the conversion, whatever its body does */
int call(pos_fn *f) CERASTES_REQUIRES(f != NULL) { return f(1); }
int main(void) { return call(same); }
