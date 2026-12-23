#include <cerastes.h>
#include <stddef.h>

struct w;
typedef void on_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self)) CERASTES_ENSURES(cerastes_owns(*self));
struct w { on_fn *cb; int n; };
int main(void) { return 0; }
