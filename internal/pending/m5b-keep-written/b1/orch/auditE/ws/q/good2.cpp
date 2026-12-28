#include <cstdint>
#include <cerastes.h>
long f() CERASTES_ENSURES(r, r == 8) { std::int_fast32_t a = INT_FAST32_MAX; return (long)sizeof(a); }
