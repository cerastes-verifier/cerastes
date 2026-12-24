#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
int main(void) { kept = 0; 0; int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
