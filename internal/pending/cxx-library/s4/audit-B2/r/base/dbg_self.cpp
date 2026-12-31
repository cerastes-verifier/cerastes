#include <cerastes.h>
#include <vector>
#define _GLIBCXX_DEBUG _GLIBCXX_DEBUG
int size() CERASTES_ENSURES(r, r == 24) { return sizeof(std::vector<int>); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 24 ? 0 : 1; }
