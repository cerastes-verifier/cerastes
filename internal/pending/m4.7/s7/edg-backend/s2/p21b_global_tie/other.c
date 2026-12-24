#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
extern int *g; void use(void);
void refill(void) { free(g); g = where(); }
int main(void) { g = malloc(sizeof(int)); use(); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
