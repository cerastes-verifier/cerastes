// expect: rejected cerastes-config_macro_read @ L8
// mode: c++20
// twin: tests/annotations/build_check_libstdcxx.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6, the exemption from `config_macro_read`: an `#undef` whose name stands behind a comment over two lines takes the macro back all the same.
#include <cstddef>
#include <cerastes.h>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#undef /*
*/ _GLIBCXX_DEBUG
int main() { return 0; }
