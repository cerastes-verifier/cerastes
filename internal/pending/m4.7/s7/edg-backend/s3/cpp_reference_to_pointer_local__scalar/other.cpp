#include <cstdio>
static int other; static int *kept;
int *get() { return kept ? kept : &other; }
void keep(int *const &p) { kept = p; }
void where();
int main() { where(); where(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
