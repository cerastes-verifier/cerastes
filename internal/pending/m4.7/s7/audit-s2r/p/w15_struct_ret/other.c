#include <stdio.h>
#include <stddef.h>
int run(void);
static int *kept;
void keep(int *p) { kept = p; }
struct R { int *p; };
struct R get(void) { struct R r = { kept }; return r; }
int main(void) { int r = run(); printf("s = %d (the check says 3)\n", r); return r != 3; }
