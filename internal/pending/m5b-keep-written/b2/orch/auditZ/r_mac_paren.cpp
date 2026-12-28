#include <cerastes.h>
#include <string>
#include <type_traits>
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long k) CERASTES_ENSURES(r, r == 2) { return 2; }
#define M (std::conditional_t<(sizeof(std::string) == 24), int, long>{})
int main() CERASTES_ENSURES(r, r == 1) { return g(M); }
