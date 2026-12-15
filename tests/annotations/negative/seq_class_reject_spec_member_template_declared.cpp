// expect: rejected cerastes-sequence @ L16
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X should-fix 3 (d); home M7): a member template explicitly specialized by the user and only declared: the use is refused
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: x4 measurement (audit-x/p/id_*spec*.cpp): the member call refused (`sequence`)
#include <cerastes.h>
#include <stddef.h>

template <>
template <>
int cerastes::seq<int>::operator[]<int>(int) const noexcept;

void use_index(void)
{
  CERASTES_CHECK(cerastes::seq<int>(3)[0] == 3);  // <- here
}
