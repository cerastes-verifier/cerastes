#include <chrono>
#include <vector>
#include <cerastes.h>
using Clock = std::chrono::steady_clock; using P = std::chrono::time_point<Clock, Clock::duration>; using R = std::chrono::duration<Clock::rep, Clock::period>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
