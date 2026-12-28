#include <cerastes.h>
typedef int Fn(int);
unsigned long f(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(Fn); }
int main(void) { return (int)f(); }
