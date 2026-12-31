#include <cerastes.h>
#ifdef __CERASTES__
#include <string>
#else
#include <string>
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
