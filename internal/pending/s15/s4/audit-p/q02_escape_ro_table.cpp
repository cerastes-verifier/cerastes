#include <cerastes.h>
static int g = 5;
static int *const tab[1] = {&g};
int *const *gt = tab;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
