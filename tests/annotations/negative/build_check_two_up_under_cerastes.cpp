// expect: rejected cerastes-config_macro_read @ tests/annotations/headers/build_check_guarded.h:L3
// mode: c++20
// twin: tests/annotations/build_check_in_header.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: a header that is included from a header that stands under `#ifdef __CERASTES__`: every `#include` up to the primary file is judged.
#include <cstddef>
#include <cerastes.h>
#ifdef __CERASTES__
#include "../headers/build_check_mid.h"
#endif
int main() { return 0; }
