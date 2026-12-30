#include <functional>
#include <string>
#include <vector>
#include <cerastes.h>
typedef std::function<void(const std::string&, int)> C; using D = std::function<bool(const std::vector<int>& xs, std::size_t i)>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
