#include <stdio.h>
#include <stddef.h>
static int other;
static int **kept;
void tick(void) { if (kept) *kept = &other; }
int *get(void) { return &other; }
int **where(void);
int main(void) { kept = where(); where(); int v = other; printf("v = %d (the check says 5)\n", v); return v == 5 ? 0 : 1; }
