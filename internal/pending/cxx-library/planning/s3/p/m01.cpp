#include <version>
#include <cerastes.h>
int f()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef __cpp_lib_atomic_shared_ptr
    return 1;
#else
    return 2;
#endif
}
int main() { return f(); }
