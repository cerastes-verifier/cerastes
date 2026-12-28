#include <cerastes.h>
struct H { int *m; int n; };
static int g = 5;
static const H ch = {&g, 1};
static const H *gh = &ch;
const H **gpp = &gh;
int main() { CERASTES_CHECK(g == 5); return g - 5; }
