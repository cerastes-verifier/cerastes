#include <cerastes.h>
#include <stddef.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int elsewhere(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0); /* its own file may be wrong: nothing here looks at the body */
static step_fn *current = elsewhere;
int main(void) { int v = current(1); CERASTES_CHECK(v >= 0); return 0; }
