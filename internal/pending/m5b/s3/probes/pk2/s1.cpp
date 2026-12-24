#include <cerastes.h>
struct Y; void f(void) { (void)sizeof(struct __attribute__((ms_struct)) Y *); }
struct Y { int a : 1; char c; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(struct Y) - 7; }
