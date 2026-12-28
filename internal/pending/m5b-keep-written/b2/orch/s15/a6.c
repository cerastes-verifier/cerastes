#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(void) { const struct item s = {1, 2, {3, 4}}; __typeof__(s.id) x = 5; *(int *)&x = 6; return x; }
