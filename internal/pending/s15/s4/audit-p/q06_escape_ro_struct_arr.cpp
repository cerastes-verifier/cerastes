#include <cerastes.h>
struct H { int *m; int n; };
static int g = 5;
static const H ca[2] = {{&g, 1}, {&g, 2}};
const H *ga = ca;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
