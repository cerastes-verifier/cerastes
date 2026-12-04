// audit C-c D: the old ordering text: code, an ordering the front end may fold
#include <cerastes.h>
int g[4];
int f(void) { return &g[1] < &g[2]; }
