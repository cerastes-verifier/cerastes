#include <cerastes.h>
#include <stddef.h>

/* what is trusted: a declared-only function's contract is an implementer; nothing checks its body */
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int ext(int x) CERASTES_REQUIRES(0 <= x) CERASTES_ENSURES(r, r >= 0);
int call(step_fn *f) CERASTES_REQUIRES(f != NULL) CERASTES_ENSURES(r, r >= 0) { return f(1); }
int main(void) { return call(ext); }
