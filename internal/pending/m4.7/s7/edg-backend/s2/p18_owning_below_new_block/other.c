#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
struct box { int *p; };
struct box *use(void);
struct box *get(void) { struct box *b = malloc(sizeof *b); b->p = where(); return b; }
int main(void) { use(); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
