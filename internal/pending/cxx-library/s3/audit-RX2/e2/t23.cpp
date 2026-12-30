#include <chrono>
#include <vector>
#include <cerastes.h>
using Clock = std::chrono::steady_clock; using V = std::vector<Clock::time_point>; using D = std::chrono::duration<double, std::milli>; using W = std::vector<D>; using X = std::chrono::time_point<Clock, std::chrono::seconds>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
