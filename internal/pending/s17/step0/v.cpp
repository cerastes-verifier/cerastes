#include <cstdio>
#define REQ(...) pre(__VA_ARGS__)
#define ENS(...) post(__VA_ARGS__)
#define CHK(...) contract_assert(__VA_ARGS__)
int f(const int n)
    REQ(n > 0)
    ENS(r : r != 7)
{
    CHK(n != 3);
    return n + 2;
}
int main([[maybe_unused]] int argc, char**)
{
    std::printf("start\n");
    std::fflush(stdout);
#if K == 1
    return f(0);
#elif K == 2
    return f(5);
#elif K == 3
    return f(3);
#else
    return f(argc) != 3;
#endif
}
