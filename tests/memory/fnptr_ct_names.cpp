// expect: verified
// expect: native-ok
// Pins: record 0076 item 12 (question 735): two contract types of one name with different function types are accepted, and one typedef reached through a using-declaration and through a using-directive is one type with its contract
#include <cerastes.h>
#include <cstddef>

namespace ints
{
typedef int step(int x)
    CERASTES_REQUIRES(x >= 0 && x < 100)
    CERASTES_ENSURES(r, r > x);
} // namespace ints

namespace longs
{
typedef long step(long x)
    CERASTES_ENSURES(r, r == 0);
} // namespace longs

namespace by_declaration
{
using ints::step;
} // namespace by_declaration

namespace by_directive
{
using namespace ints;
} // namespace by_directive

int next(int x)
    CERASTES_REQUIRES(x >= 0 && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

long zero(long x)
    CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

int through_declaration(by_declaration::step *p)
    CERASTES_REQUIRES(p != nullptr)
    CERASTES_ENSURES(r, r > 3)
{
  return p(3);
}

int through_directive(by_directive::step *p)
    CERASTES_REQUIRES(p != nullptr)
    CERASTES_ENSURES(r, r > 4)
{
  return p(4);
}

long of_longs(longs::step *p)
    CERASTES_REQUIRES(p != nullptr)
    CERASTES_ENSURES(r, r == 0)
{
  return p(5L);
}

bool use()
{
  return through_declaration(next) < through_directive(next) && of_longs(zero) == 0;
}
