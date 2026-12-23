#include <cerastes.h>
struct w;
void f(struct w *p) CERASTES_REQUIRES(cerastes_owns(*p));
struct w { int n; };
