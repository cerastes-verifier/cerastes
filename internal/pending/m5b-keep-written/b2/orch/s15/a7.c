#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(void) { const struct item s = {1, 2, {3, 4}}; int x = (__typeof__(s.id)){5}; return x; }
