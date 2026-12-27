#include <string>
#include <cerastes.h>

static int g;
struct s { int* p; int n; };
static const s K[2] = {{(int*)(sizeof(std::string) - 24), 1}, {&g, 2}};
int* f() CERASTES_ENSURES(r, r == nullptr) { return K[0].p; }
