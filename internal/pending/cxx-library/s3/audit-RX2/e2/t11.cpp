#include <queue>
#include <functional>
#include <cerastes.h>
typedef std::priority_queue<int, std::vector<int>, std::greater<>> Q; typedef std::priority_queue<int, std::vector<int>, std::greater<int>> R;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
