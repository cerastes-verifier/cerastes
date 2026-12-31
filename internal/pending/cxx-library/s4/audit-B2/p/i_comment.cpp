#include <cerastes.h>
#include <string>
#ifdef __CERASTES__
#include "line.h" /* a
 b */
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
