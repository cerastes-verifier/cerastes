// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c++20
// twin: tests/memory/fnptr_ct_names.cpp
// Pins: record 0076 item 12 (question 735; audit F S2): an inline namespace and its parent make one name of two contract types: refused at the later typedef
#include <cerastes.h>

namespace outer
{
inline namespace inner
{
typedef int step(int x)
    CERASTES_ENSURES(r, r >= 0);
} // namespace inner
typedef int step(int x)  // <- here
    CERASTES_ENSURES(r, r >= 1);
} // namespace outer

bool take(outer::step *p)
{
  return p != nullptr;
}
