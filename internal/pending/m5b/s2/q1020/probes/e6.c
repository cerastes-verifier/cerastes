#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define F(...) F2(void); int k(void)
int k(void) CERASTES_ENSURES(r, r == 1);
/* cerastes: defines F, which returns a null pointer.  Another compiler, after ID's rescan: declares F2 and defines k, which breaks k's contract */
ID(int *F CERASTES_OWNING (void)) { return 0; }
int h(void) CERASTES_ENSURES(r, r == 1) { return k(); }
