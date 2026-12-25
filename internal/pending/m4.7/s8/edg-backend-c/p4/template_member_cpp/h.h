#include <cerastes.h>
#include <stddef.h>
namespace { template<class U> struct T { static inline int x = 0; int pad; }; }
int *where()
    CERASTES_ENSURES(r, r == &T<int>::x);
