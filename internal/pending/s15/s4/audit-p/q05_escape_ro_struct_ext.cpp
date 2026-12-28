#include <cerastes.h>
struct H { int *m; int n; };
static int g = 5;
extern const H ch = {&g, 1};
int main() { CERASTES_CHECK(g == 5); return g - 5; }
