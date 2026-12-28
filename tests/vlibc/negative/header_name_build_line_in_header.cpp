// expect: rejected cerastes-line_directive_in_verify @ tests/vlibc/headers/header_name_build_line_l5h.h:L2
// mode: c++20
// twin: tests/vlibc/header_name_build_line_skipped.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10, Audit X1's l5.cpp: the directive in a header of the program.  Native binary (g++-16, g++, clang++-21): `main` returns 7; the claim of `arm` is 1.
// Written from Audit X1's program and the gate's tag, before instance D's build was run on it.
#include <string>
#include <vlibc/cstdlib>
#include "../headers/header_name_build_line_l5h.h"
#include <vlibc/stdlib.h>
int other(int vlibc_, int abs) { return vlibc_ < abs ? 1 : 0; }
int main() { return arm(); }
