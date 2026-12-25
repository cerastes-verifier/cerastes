#include <cerastes.h>
#include <stddef.h>
static int n = 1;
int *make(void) CERASTES_ENSURES(r, r != NULL);
void bump(int *p [[cerastes::owning(n)]]);
