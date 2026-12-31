#include <string>
#include <cerastes.h>

int main() CERASTES_ENSURES(r, r == 0) { return sizeof(std::string) == 32 ? 0 : 1; }
