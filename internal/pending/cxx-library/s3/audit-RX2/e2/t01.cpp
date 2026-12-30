#include <unordered_map>
#include <string>
#include <vector>
#include <cerastes.h>
typedef std::unordered_map<std::string, std::vector<int>> M; typedef std::vector<M> VM; typedef M::value_type V; typedef std::vector<M::const_iterator> I;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
