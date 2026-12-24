#include <stdio.h>
#include <stddef.h>
extern int x;
int **where(void);
static int **kept;
void tick(void) { if (kept) *kept = &x; }
int main(void) { kept = where(); where(); printf("x = %d (the check says 5)\n", x); return x != 5; }
