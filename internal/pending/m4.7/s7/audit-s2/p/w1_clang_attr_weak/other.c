#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
void bump(int *p) { *p = 1; kept = p; }
int use(void);
int main(void) { int v = use(); printf("s = %d (the check says 3)\n", v); return v != 3; }
