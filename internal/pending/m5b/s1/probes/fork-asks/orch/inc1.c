#include <cerastes.h>
#include <stddef.h>
struct w;
typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self));
struct w { cb_fn *cb; int n; };
void f(struct w *p) CERASTES_REQUIRES(cerastes_owns(*p));
