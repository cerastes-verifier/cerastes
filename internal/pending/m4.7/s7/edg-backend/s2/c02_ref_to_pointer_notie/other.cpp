#include <cstdio>
#include <cstdlib>
int *where(); int *use(int *p);
void get(int *&p) { free(p); p = where(); }
int main() { use(static_cast<int *>(malloc(sizeof(int)))); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
