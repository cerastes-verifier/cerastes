#include <cerastes.h>
struct H { int *m; int n; };
static int g = 5;
static const H ch = {&g, 1};
extern const H *const ph = &ch;
int main() { int n = ph->n; CERASTES_CHECK(g == 5 && n == 1); return g - 5; }
