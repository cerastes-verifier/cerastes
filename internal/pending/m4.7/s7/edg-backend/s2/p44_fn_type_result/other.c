#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
typedef int *getter_t(void); int *use(getter_t *g);
static int *mine(void) { return where(); }
int main(void) { use(mine); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
