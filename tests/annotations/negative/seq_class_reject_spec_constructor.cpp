// expect: rejected cerastes-unsupported_annotation_expression @ L22
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (Audit X should-fix 3 (d); home M7): the default and the copy constructor explicitly specialized by the user with bodies: a construction after them is not the header's constructor, refused when it reaches an annotation (`an expression of kind enk_temp_init`)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: x4 measurement (audit-x/p/id_*spec*.cpp): the construction in the `check` refused as `an expression of kind enk_temp_init` (Audit X note 5: a temporary of a lookalike), the two definitions themselves not refused
#include <cerastes.h>
#include <stddef.h>

template <>
inline cerastes::seq<int>::seq() noexcept
{
}

template <>
inline cerastes::seq<int>::seq(const seq&) noexcept
{
}

void use_constructor(void)
{
  CERASTES_CHECK(cerastes::seq<int>().size() == 0);  // <- here
}
