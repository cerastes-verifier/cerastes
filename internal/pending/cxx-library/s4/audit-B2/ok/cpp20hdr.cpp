#include <cerastes.h>
#include <string>
#if __cplusplus >= 202002L
#include "line.h"
#endif
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
