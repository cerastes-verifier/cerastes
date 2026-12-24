#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
extern void *vp;
int main(void) { kept = ((int *(*)(void))vp)(); ((int *(*)(void))vp)(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
