#include <cerastes.h>
static int g = 5;
static int *const tab[1] = {&g};
extern int *const *const pt = tab;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
