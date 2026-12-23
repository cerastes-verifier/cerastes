#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x && x < 9) CERASTES_ENSURES(r, r >= 0);
struct w { step_fn *cb; int n; };
CERASTES_PREDICATE bool win(struct w *p) { return cerastes_owns_block(p) && p->cb != NULL && p->n > 0; }
void f(struct w *p) CERASTES_REQUIRES(win(p)) CERASTES_ENSURES(win(p)) { }
int main(void) { return 0; }
