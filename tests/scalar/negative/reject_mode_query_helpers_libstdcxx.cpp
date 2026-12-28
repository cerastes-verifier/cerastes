// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// twin: tests/scalar/mode_query_system_headers.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0020, question 1610: libstdc++'s own queries of the mode, `__gnu_debug::__valid_range`, `__valid_range_aux`, `__can_advance` (the answer of the first two is `true` when it is evaluated while the program is compiled) and `__gnu_debug::__check_singular`, each refused by name where a verified file writes them, in an expression that the front end evaluates and hands on nothing of.
// Pre-registered from record 0020, question 1610 and the il-analyst's search of libstdc++'s headers (S/il-analyst/counterparts.md section 9), before the names were in the driver's list.
#include <debug/safe_iterator.h>
#include <cerastes.h>

static constexpr char Text[3] = "ab";

static_assert(true ? true : __gnu_debug::__valid_range(Text, Text + 2));  // <- here
static_assert(true ? true : __gnu_debug::__check_singular(0));  // <- here
static_assert(true ? true : __gnu_debug::__valid_range_aux(Text, Text + 2, std::input_iterator_tag()));  // <- here
static_assert(true ? true : __gnu_debug::__can_advance(Text, 1));  // <- here

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
