#include <stdio.h>
#include <stdlib.h>
static int *k;
static void end(void) { printf("s = %d (the check says 3)\n", *k); }
void keep(int *p) { k = p; atexit(end); }
int *get(void) { return k; }
