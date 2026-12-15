// expect: error overflow @ L14
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_first_last.cpp
// Pins: 0074 items 6 and 12 (Part X mutation lane, session 6, record 0067 item 10): `last(n)` with a `signed char` count known to be non-negative and the length bounded above (`s.size() < 1000 && 0 <= n`): the rows `size()` fits and `n` fits hold, the unsigned subtraction `size() - n` is the first failing row (`overflow`), a row of `last` that no program fails first with a count that may be negative (the `conversion` row of the count comes first) or a length with no bound (item 6's `conversion` row comes first)
// Pre-registered from the mutation lane's owed list (session 6), before any run: one error, category `overflow` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_signed(cerastes::seq<int> s, signed char n)
    CERASTES_REQUIRES(s.size() < 1000 && 0 <= n)
{
  return s.last(n);  // <- here
}
