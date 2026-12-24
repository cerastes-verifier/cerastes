#include <cstdio>
#include "proto.h"
int calls = 0;
bool bad(int n) { if (n == 7) throw 1; return n > 0; }
int f(int n) REQUIRES(bad(n)) { ++calls; return n; }
int main()
{
    int r = 0;
    try { r = f(7); } catch (int) { std::puts("caught"); }
    std::printf("after the throw: r=%d calls=%d active=%d\n", r, calls, cerastes::detail_::active_); std::fflush(stdout);
    r = f(-1);
    std::printf("second: r=%d calls=%d active=%d\n", r, calls, cerastes::detail_::active_);
}
