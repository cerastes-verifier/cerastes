#include <cerastes.h>
static int g = 3;
static auto q = 1 ? (void *)(int)(float)0 : &g;
int f(void) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(*q); }
int main(void) { return f(); }
