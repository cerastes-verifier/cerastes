// expect: rejected cerastes-sequence @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X should-fix 3 (d); home M7): a member explicitly specialized by the user and only declared (no body): the use is refused, the routine is not the header's
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: x4 measurement (audit-x/p/id_*spec*.cpp): the member call refused (`sequence`)
#include <cerastes.h>
#include <stddef.h>

template <>
decltype(sizeof 0) cerastes::seq<int>::size() const noexcept;

void use_size(void)
{
  CERASTES_CHECK(cerastes::seq<int>().size() == 0);  // <- here
}
