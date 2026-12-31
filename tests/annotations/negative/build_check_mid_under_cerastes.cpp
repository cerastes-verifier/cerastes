// expect: rejected cerastes-config_macro_read @ tests/annotations/headers/build_check_guarded.h:L3
// mode: c++20
// twin: tests/annotations/build_check_in_header.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: Pins: record 0083 item 6, the exemption from `config_macro_read`: the `#include` under `#ifdef __CERASTES__` stands in a header, neither in the line's file nor in the primary file.
#include <cstddef>
#include <cerastes.h>
#include "../headers/build_check_mid_group.h"
int main() { return 0; }
