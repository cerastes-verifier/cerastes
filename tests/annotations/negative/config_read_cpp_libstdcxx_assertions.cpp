// expect: rejected cerastes-config_macro_read @ L10
// expect: rejected cerastes-config_macro_read @ L16
// mode: c++20
// twin: tests/annotations/config_define_libstdcxx_assertions.cpp
// Pins: record 0011's amendment of 2026-12-28, item (3) (Audit W1, finding 3): `_GLIBCXX_ASSERTIONS` and `_GLIBCXX_EXTERN_TEMPLATE` are group B of the closed list, since libstdc++ defines them by `__OPTIMIZE__`: a program that reads them follows the build's `-O`.
// Pre-registered from the record, before edg-backend-B's rule was in the binary.
#include <string>
#include <cerastes.h>

#ifdef _GLIBCXX_ASSERTIONS  // <- here
#define ARM 1
#else
#define ARM 2
#endif

#if _GLIBCXX_EXTERN_TEMPLATE  // <- here
#define BRM 1
#else
#define BRM 2
#endif

int arm(void)
    CERASTES_ENSURES(r, r == 0)
{
  return ARM + BRM;
}
