// expect: verified
// expect: native-ok
// mode: c23, c++20
// The pragmas that cerastes accepts: `GCC diagnostic`, `push_macro` and `pop_macro`, and any pragma in a part of the file that the preprocessor skips.
// Derived from tests/scalar/pragma_diagnostic_ok.c and tests/scalar/pragma_skipped_group_ok.c.
// tag::source[]
#include <cerastes.h>
#define LIMIT 10
#pragma GCC diagnostic push
#pragma GCC diagnostic error "-Wshadow"
#pragma push_macro("LIMIT")
#undef LIMIT
#define LIMIT 20
int high(void) CERASTES_ENSURES(r, r == 20) { return LIMIT; }
#pragma pop_macro("LIMIT")
int low(void) CERASTES_ENSURES(r, r == 10) { return LIMIT; }
#pragma GCC diagnostic pop
#ifdef _MSC_VER
#pragma warning(push)
#endif
// end::source[]
