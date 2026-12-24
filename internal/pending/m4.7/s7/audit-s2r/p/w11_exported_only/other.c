#include <stdio.h>
#include <stddef.h>
int run(void);
static int *kept;
void keep(int *p) { kept = p; }
int *get(void) { return kept; }
void other_run(void);
void tick(void) { other_run(); }
int main(void) { int r = run(); printf("s = %d (the check says 3)\n", r); return r != 3; }
