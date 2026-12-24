#include <stdio.h>
#include <stdlib.h>
int **where(void); int *use(void);
static int *other;
int **get(void) { void *v = where(); other = v; return &other; }
static void report(void) { int *now = *where(); printf("s == NULL: %d (the check says 1)\n", now == NULL); fflush(stdout); _Exit(now == NULL ? 0 : 1); }
int main(void) { use(); report(); return 0; }
