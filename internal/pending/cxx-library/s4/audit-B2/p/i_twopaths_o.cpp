#include <cerastes.h>
#include <string>
#ifdef __CERASTES__
#include "lineo.h"
#endif
#include "lineo.h"
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
