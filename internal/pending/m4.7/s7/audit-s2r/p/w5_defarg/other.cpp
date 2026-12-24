#include <stdio.h>
#include <stddef.h>
extern "C" int run();
static int *kept;
extern "C" void keep(int *p) { kept = p; }
extern "C" int *get() { return kept; }
int main() { int r = run(); printf("s = %d (the check says 3)\n", r); return r != 3; }
