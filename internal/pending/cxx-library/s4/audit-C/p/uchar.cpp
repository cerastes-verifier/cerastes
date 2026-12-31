#include <cstddef>
#include <cerastes.h>

int main() CERASTES_ENSURES(r, r == 0) { char c = static_cast<char>(200); return c < 0 ? 0 : 1; }
