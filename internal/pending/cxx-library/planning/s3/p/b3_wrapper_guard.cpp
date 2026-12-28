#include <cstdlib>
#include <cerastes.h>
#ifdef _GLIBCXX_STDLIB_H
#error the wrapper stdlib.h was read
#endif
int f()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
int main() { return f() - 1; }
