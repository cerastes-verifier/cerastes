// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libstdc++-16
// Pins: record 0083 item 6 (Audit B): the line in a header of the program, under an include guard and under `#pragma once`, is accepted.
#include <cstddef>
#include <cerastes.h>
#include "headers/build_check_guarded.h"
#include "headers/build_check_guarded.h"
#include "headers/build_check_once.h"
#include "headers/build_check_once.h"

int f(int n)
    CERASTES_REQUIRES(n >= 0 && n < 100)
    CERASTES_ENSURES(r, r == n + 1)
{
    return n + 1;
}

int main() CERASTES_ENSURES(r, r == 0) { return f(1) == 2 ? 0 : 1; }
