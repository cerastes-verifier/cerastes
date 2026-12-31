// expect: rejected cerastes-config_macro_read @ tests/annotations/headers/build_check_guarded.h:L3
// mode: c++20
// twin: tests/annotations/build_check_in_header.cpp
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6 (Audit B): a header with the line, included under `#ifdef __CERASTES__`, is read by no build; the refusal stands at the line.
#include <cstddef>
#include <cerastes.h>

#ifdef __CERASTES__
#include "../headers/build_check_guarded.h"
#endif

int main() { return 0; }
