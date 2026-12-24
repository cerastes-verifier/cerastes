#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
struct ops { int n; int *(*g)(void); }; extern const struct ops o;
int main(void) { kept = o.g(); o.g(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
