#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
step_fn *hook;
int main(void) { return hook(1); } /* BAD */
