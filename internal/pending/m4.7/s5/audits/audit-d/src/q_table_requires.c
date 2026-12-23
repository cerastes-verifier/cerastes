#include <cerastes.h>
#include <stddef.h>

/* a table call needs the type's `requires` too, whatever the page's "nothing more" says */
typedef int op_fn(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, 0 <= r);
static int inc(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, 0 <= r) { return x + 1; }
static op_fn *const table[] = {inc, inc};
int dispatch(int op, int x) CERASTES_REQUIRES(0 <= op && op < 2) { return table[op](x); } /* BAD */
int main(void) { return 0; }
