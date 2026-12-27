#include <cerastes.h>
struct B { int b : 3; };
unsigned long f(struct B* s) CERASTES_ENSURES(r, r == 4) { return sizeof(s->b = 0); }
int main(void) CERASTES_ENSURES(r, r == 4) { return (int)f(0); }
