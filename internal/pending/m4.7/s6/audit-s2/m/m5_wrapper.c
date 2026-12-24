#include <cerastes.h>
#include <stddef.h>
char *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *slot(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *pick(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r)) { return slot(); }
int count(void) { static int n; if (n < 5) { n = n + 1; } return n; }
int use(void) { char *p = get(); *p = 0; return count(); }
