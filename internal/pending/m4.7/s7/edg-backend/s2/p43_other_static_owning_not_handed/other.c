#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
void use(void);
void tick(void) { }
int main(void) { use(); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
