#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
int *use(int *p0);
void get(int **out) { free(*out); *out = where(); }
int main(void) { use(malloc(sizeof(int))); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
