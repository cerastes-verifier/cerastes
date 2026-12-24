#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
struct box { int *p; };
void use(struct box *o);
void refill(struct box *o) { free(o->p); o->p = where(); }
int main(void) { struct box *b = calloc(1, sizeof *b); use(b); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
