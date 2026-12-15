// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_construct.cpp
// Pins: 0074 item 12 (the element constructor): `cerastes::seq<signed char>(x)` with `x` an `int` that may be 128: the element's `conversion` row ("the value may not fit"), at the `check`, one error (no function result carries the sequence, so no implied `ensures`)
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the check line (the C spelling's `seq_of_conversion_check_fail.c`)
#include <cerastes.h>
#include <stddef.h>

void in_check([[maybe_unused]] int x)
    CERASTES_REQUIRES(0 <= x && x <= 128)
{
  CERASTES_CHECK(cerastes::seq<signed char>(x).size() == 1);  // <- here
}
