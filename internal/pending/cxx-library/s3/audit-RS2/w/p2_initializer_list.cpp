#include <cerastes.h>
#include <initializer_list>
#include <unordered_set>
int f() CERASTES_ENSURES(r, r == 16) { return (int)sizeof(std::initializer_list<int>); }
