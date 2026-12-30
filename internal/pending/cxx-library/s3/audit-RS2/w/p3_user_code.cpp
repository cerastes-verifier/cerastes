#include <cerastes.h>
#include <unordered_set>
int use() { std::unordered_set<int>* p = nullptr; return p == nullptr; }
int f() CERASTES_ENSURES(r, r == 16) { return (int)sizeof(std::initializer_list<int>); }
