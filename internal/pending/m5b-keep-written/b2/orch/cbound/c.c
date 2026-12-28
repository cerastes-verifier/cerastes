#include <cerastes.h>
int f(int *p, int a) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(*(1 ? (void *)(0 && a) : p)); }
int main(void) { int x = 0; return f(&x, 1); }
