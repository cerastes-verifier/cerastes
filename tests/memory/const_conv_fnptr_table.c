// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `K *const *` to `K **` conversion (here `unop const *` to `unop *`, `unop` a pointer to function): a callee that owns a range over a pointer to `const` writes through the cast, and a `static const` table is read through the cast only
// Pre-registered from record 0078 item 3 (Part C), before any run: verified
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const ct[2] = {inc, dec};

void redirect(unop const *t)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2))
    CERASTES_ENSURES(cerastes_owns_range(t, 2) && t[0] == dec)
{
  unop *w = (unop *)t;
  w[0] = dec;
}

int mutable_table(void)
{
  unop t[2] = {inc, inc};
  redirect(t);
  CERASTES_CHECK(t[0] == dec);
  return t[0](5);
}

int read_static(int x)
{
  unop *q = (unop *)ct;
  return q[1](x);
}
