// expect: rejected cerastes-sequence @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M7; a specialization of the header's template is a lookalike): an explicit specialization `cerastes::seq<long>` reopened by the user, used as a `pure` function's parameter: not the header's class, refused
// Pre-registered from record 0074 (Part X), before any run: one rejection `sequence` at the function (edg-backend-x report 1 section 2: an instance whose class is specialized is a lookalike)
#include <cerastes.h>
#include <stddef.h>

namespace cerastes {
template <>
class seq<long>
{
public:
  seq() noexcept {}
  long first_one() const noexcept { return 1; }
};
} // namespace cerastes

CERASTES_PURE long own_specialization(cerastes::seq<long> s)  // <- here
    CERASTES_ENSURES(r, r == 1)
{
  return s.first_one();
}
