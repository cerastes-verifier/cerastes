// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_construct.cpp
// Pins: 0074 item 12 (the element constructor, mixed element types): `cerastes::seq<int>(big)` with `big` a `long long` that the `requires` bounds by 2^32 but not by `INT_MAX`: the narrowing `conversion` row at the check
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the check line
#include <cerastes.h>
#include <stddef.h>

void narrow([[maybe_unused]] long long big)
    CERASTES_REQUIRES(0 <= big && big <= 4294967296LL)
{
  CERASTES_CHECK(cerastes::seq<int>(big).size() == 1);  // <- here
}
