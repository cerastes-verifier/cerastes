#include <stdio.h>
static int other;
static int *kept;
void bump(int *p) { *p = 1; kept = p; }
int *get(void) { return kept ? kept : &other; }
int use(void);
int main(void) { int v = use(); printf("s = %d (the check says 3)\n", v); return v != 3; }
