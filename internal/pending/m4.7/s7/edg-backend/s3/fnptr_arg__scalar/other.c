#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
typedef void sink_t(int *p);
static void keep(int *p) { kept = p; }
void where(sink_t *k);
int main(void) { where(keep); where(keep); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
