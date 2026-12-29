#include <source_location>
#include "nx.h"
int foo(const char*) noexcept(std::source_location::current().column() > 40);
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  decltype(&foo) q = nullptr; return pick(q);
}
int main() { return f(); }
