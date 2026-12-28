#include <string>
#include <cerastes.h>

static int g;
struct s { int* p[2]; int n; };
static const s K = {{(int*)(sizeof(std::string) - 24), &g}, 1};
int* f() CERASTES_ENSURES(r, r == nullptr) { return K.p[0]; }
