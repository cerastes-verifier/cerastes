#include <cstdio>
#include <cerastes.h>
int calls = 0;
CERASTES_PREDICATE bool bad(int n) { if (n == 7) throw 1; return n > 0; }
int f(int n) CERASTES_REQUIRES(bad(n)) { ++calls; return n; }
int g(const int n)
    CERASTES_ENSURES(r, bad(r))
{
    return n;
}
void h(int n) { CERASTES_CHECK(bad(n)); ++calls; }
static void state(const char* when)
{
    std::printf("%s: calls=%d active=%d mark=%d\n", when, calls, int(cerastes::detail_::active_), int(cerastes::detail_::mark_flag_));
    std::fflush(stdout);
}
int main()
{
    try { (void)f(7); } catch (int) { std::puts("caught pre"); }
    state("after pre");
    try { (void)g(7); } catch (int) { std::puts("caught post"); }
    state("after post");
    try { h(7); } catch (int) { std::puts("caught assert"); }
    state("after assert");
    (void)f(1); (void)g(1); h(1);
    state("after true clauses");
    (void)f(-1);
    state("after a false clause");
}
