// expect: rejected cerastes-config_macro_read @ tests/annotations/headers/build_check_line.h:L1
// mode: c++20
// twin: tests/annotations/build_check_in_header.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: a header that is included twice, once under `#ifdef __CERASTES__`, is refused: the place is exempt only where every inclusion of it is.
#include <cstddef>
#include <cerastes.h>
#ifdef __CERASTES__
#include "../headers/build_check_line.h"
#endif
#include "../headers/build_check_line.h"
int main() { return 0; }
