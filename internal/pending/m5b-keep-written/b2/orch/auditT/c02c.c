#include <cerastes.h>
int f(int a, int *p) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(({ __auto_type t = (1 ? (void *)((void)0, 0) : p); *t; })); }
int main(void) CERASTES_ENSURES(r, r == 4) { int x = 0; return f(0, &x); }
