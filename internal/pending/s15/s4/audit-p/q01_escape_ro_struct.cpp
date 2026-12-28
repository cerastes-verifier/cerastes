#include <cerastes.h>
struct H { int *m; int n; };
static int g = 5;
static const H ch = {&g, 1};
const H *gh = &ch;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
