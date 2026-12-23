#include <cerastes.h>
#include <stdlib.h>
#define ID(...) __VA_ARGS__
/* cerastes: a function F whose result is owned; natively, after ID's rescan, F(void) is the macro */
#define F(...) G(void)
ID(int *F CERASTES_OWNING (void)) { return NULL; }
int h(void) CERASTES_ENSURES(r, r == 1) { return 1; }
