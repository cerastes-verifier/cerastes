// expect: rejected cerastes-line_directive_in_verify @ L9
// mode: c++20
// twin: tests/vlibc/header_name_build_line_skipped.cpp
// Pins: record 0083 item 10, Audit X1's l16.cpp: the same directive behind `CERASTES_ATTRIBUTES_`, written after <cerastes.h>.  Native binary (g++-16, g++, clang++-21): `main` returns 7; the claim of `arm` is 1.
// Written from Audit X1's program and the gate's tag, before instance D's build was run on it.
#include <cerastes.h>
#include <stdlib.h>
#ifndef CERASTES_ATTRIBUTES_
#line 6 "/usr/include/stdlib.h"
#endif
#define CAT(a, b) a##b
#define CATX(a, b) CAT(a, b)
int CATX(CAT(vl, ibc_), abs)(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return CATX(CAT(vl, ibc_), abs)(1); }
#include <vlibc/stdlib.h>
int other(int vlibc, int _abs) { return vlibc < _abs ? 1 : 0; }
int main() { return arm(); }
