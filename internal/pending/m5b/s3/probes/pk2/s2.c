#include <cerastes.h>
struct Y; void f(void) { (void)sizeof(struct __attribute__((scalar_storage_order("big-endian"))) Y *); }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(struct Y) - 7; }
