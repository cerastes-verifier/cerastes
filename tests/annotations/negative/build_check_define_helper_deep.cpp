// expect: rejected cerastes-config_macro_read @ L12
// mode: c++20
// twin: tests/annotations/build_check_other_names.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6 (ii), the exemption from `config_macro_read`: nor of a `#define` of a helper that only another helper of the line names, that only the build reads.
#include <cstddef>
#include <cerastes.h>
#include <vector>
#ifndef __CERASTES__
#define CERASTES_BUILD_TEXT_(x) "_GLIBCXX_DEBUG()"
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int main() { return 0; }
