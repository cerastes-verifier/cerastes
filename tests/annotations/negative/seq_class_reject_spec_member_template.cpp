// expect: rejected cerastes-unsupported_declaration @ L14
// expect: rejected cerastes-sequence @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X should-fix 3 (d); home M7): a member template of the header's class explicitly specialized by the user with a body (`operator[]<int>` returns 7): the body is refused and so is the use
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: x4 measurement (audit-x/p/id_*spec*.cpp): the body of a template specialization at the opening brace of the body (`unsupported_declaration`) and the member call at the use (`sequence`)
#include <cerastes.h>
#include <stddef.h>

template <>
template <>
inline int cerastes::seq<int>::operator[]<int>(int) const noexcept
{  // <- here
  return 7;
}

void use_index(void)
{
  CERASTES_CHECK(cerastes::seq<int>(3)[0] == 3);  // <- here
}
