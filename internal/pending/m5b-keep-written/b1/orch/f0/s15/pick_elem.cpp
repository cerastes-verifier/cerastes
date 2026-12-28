#include <string>
#include <cerastes.h>

static int g;
static int h;
struct s { int* p; int n; };
static const s K[2] = {{(sizeof(std::string) == 24) ? &g : &h, 1}, {&g, 2}};
int* f() CERASTES_ENSURES(r, r == &g) { return K[0].p; }
