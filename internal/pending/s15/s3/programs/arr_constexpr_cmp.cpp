#include <string>
#include <cerastes.h>

static int g;
constexpr int* T[2] = {(&g + 1 == &g) ? &g : nullptr, &g};
int* f() CERASTES_ENSURES(r, r == nullptr) { return T[0]; }
