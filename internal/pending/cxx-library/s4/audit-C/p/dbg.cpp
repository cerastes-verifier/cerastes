#include <vector>
#include <cerastes.h>

int main() CERASTES_ENSURES(r, r == 0) { return sizeof(std::vector<int>) == 24 ? 0 : 1; }
