#include <cstdio>
static int other; static int *kept;
int *get() { return kept ? kept : &other; }
int &where();
int main() { kept = &where(); where(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
