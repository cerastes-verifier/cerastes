#include <cerastes.h>
#include <string>
#if defined(__CERASTES__) && __cplusplus > 1
int g;
#endif
#include "proj.h"
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
