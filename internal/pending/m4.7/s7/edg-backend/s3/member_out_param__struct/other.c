#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
void where(int **out);
int main(void) { where(&kept); int *k = kept; where(&k); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
