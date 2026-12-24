#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
int *use(void);
int *get(void) { return where(); }
int main(void) { use(); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
