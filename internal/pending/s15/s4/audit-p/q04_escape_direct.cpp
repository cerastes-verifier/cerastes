#include <cerastes.h>
static int g = 5;
int *gd = &g;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
