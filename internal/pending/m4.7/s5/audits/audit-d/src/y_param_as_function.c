#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int call(step_fn f) CERASTES_REQUIRES(f != NULL) { return f(1); }
int main(void) { return 0; }
