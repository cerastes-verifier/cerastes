// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-sequence @ L19
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X should-fix 3 (d); home M7): a member of the header's class explicitly specialized by the user, with a body (`size()` returns 42): the body is refused and so is the use that would read it, never read as `_len`
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: x4 measurement (audit-x/p/id_*spec*.cpp): a body for a template specialization (`unsupported_declaration`, decision 0012) at the declarator, and the member call (`sequence`, "no member of the class the header declares") at the use
#include <cerastes.h>
#include <stddef.h>

template <>
inline decltype(sizeof 0) cerastes::seq<int>::size() const noexcept
{  // <- here
  return 42;
}

void use_size(void)
{
  CERASTES_CHECK(cerastes::seq<int>().size() == 0);  // <- here
}
