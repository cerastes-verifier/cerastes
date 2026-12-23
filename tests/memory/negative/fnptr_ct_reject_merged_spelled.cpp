// expect: rejected cerastes-unsupported_declaration @ L17
// expect: rejected cerastes-unsupported_declaration @ L41
// twin: tests/memory/fnptr_ct_names.cpp
// Pins: record 0076 item 12 (question 735): the two typedefs are one type though they are not spelled alike (a typedef of `int` and a `const` parameter; `extern "C"` on one), so the pair is refused at the second although two using-declarations show only one of them
#include <cerastes.h>
#include <stddef.h>

typedef int word;

namespace a1
{
typedef int spelled_apart(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
} // namespace a1

namespace b1
{
typedef word spelled_apart(const word x);  // <- here
} // namespace b1

namespace m1
{
using b1::spelled_apart;
using a1::spelled_apart;

int call(spelled_apart *p)
    CERASTES_REQUIRES(p != NULL)
{
  return p(0);
}
} // namespace m1

namespace a2
{
typedef int beside_extern_c(int x) CERASTES_REQUIRES(x > 0);
} // namespace a2

extern "C"
{
namespace b2
{
typedef int beside_extern_c(int x);  // <- here
} // namespace b2
}

namespace m2
{
using b2::beside_extern_c;
using a2::beside_extern_c;

int call(beside_extern_c *p)
    CERASTES_REQUIRES(p != NULL)
{
  return p(0);
}
} // namespace m2
