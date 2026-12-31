#include <vector>
#include <utility>
#include <map>
#include <cerastes.h>
using Key = std::pair<int, int>; using M = std::map<Key, std::vector<Key>>; using N = std::map<M::key_type, M::mapped_type>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
