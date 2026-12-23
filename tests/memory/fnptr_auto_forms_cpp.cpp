// expect: verified
// expect: native-ok
// Pins: record 0076 items 1 and 2 (question 740 (a)): the other spellings of a C++ `auto` local of a function pointer: `const auto`, `auto *` and `static auto`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

int use(limit_fn *q)
    CERASTES_REQUIRES(q != nullptr)
    CERASTES_ENSURES(r, r >= 0)
{
  const auto a = q;
  auto *b = q;
  static auto s = zero;
  CERASTES_CHECK(a == q && b == q);
  if (s == nullptr) {
    s = zero;
  }
  CERASTES_CHECK(s != nullptr);
  int y = s(2);
  int x = b(1);
  return a(x > y ? 1 : 2);
}
