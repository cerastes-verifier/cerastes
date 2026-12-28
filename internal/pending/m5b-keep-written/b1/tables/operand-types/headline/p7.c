#include <cerastes.h>
unsigned long f(int *p) CERASTES_ENSURES(r, r == 4) { return sizeof(++((struct { int b : 3; } *)0)->b); }
int main(void) CERASTES_ENSURES(r, r == 4) { return (int)f(0); }
