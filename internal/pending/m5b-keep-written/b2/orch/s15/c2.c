#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(void) { const struct item s = {1, 2, {3, 4}}; __typeof__(s.tag) x = {5, 6}; int *q = (int *)x; q[0] = 7; return x[0]; }
