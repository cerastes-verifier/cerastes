#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
struct box { int *p; };
typedef void refill_t(struct box *o); void use(struct box *o, refill_t *f);
static void mine(struct box *o) { free(o->p); o->p = where(); }
int main(void) { struct box b = {NULL}; use(&b, mine); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
