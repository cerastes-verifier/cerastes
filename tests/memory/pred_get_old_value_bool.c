// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 item 10 and P87 (c) (a `bool` getter: the macro's argument reaches it under an implicit cast to `int`): `cerastes_old_value(flag_on(f))` as an operand of `!` and `==` and as a whole clause
// Pre-registered from record 0069 item 10 and P87 (c), before any run; verifies in both modes (UNSURE: the encoder sees through the implicit `bool` to `int` cast of the variadic argument, which P87 (c) records in both modes)
#include <cerastes.h>
#include <stdlib.h>

struct flag {
  bool on;
};

CERASTES_PREDICATE bool flag(struct flag *f)
{
  return cerastes_owns_block(f);
}

CERASTES_PURE bool flag_on(struct flag *f)
    CERASTES_REQUIRES(flag(f))
{
  return cerastes_unfolding(flag(f), f->on);
}

struct flag *create_flag(bool b)
    CERASTES_ENSURES(r, flag(r) && flag_on(r) == b)
{
  struct flag *f = (struct flag *)malloc(sizeof(struct flag));
  if (f == NULL) {
    abort();
  }
  f->on = b;
  CERASTES_FOLD(flag(f));
  return f;
}

bool flag_get(struct flag *f)
    CERASTES_REQUIRES(flag(f))
    CERASTES_ENSURES(r, flag(f) && r == cerastes_old_value(flag_on(f)) && flag_on(f) == r)
{
  CERASTES_UNFOLD(flag(f));
  bool b = f->on;
  CERASTES_FOLD(flag(f));
  return b;
}

void flag_was_set(struct flag *f)
    CERASTES_REQUIRES(flag(f) && flag_on(f))
    CERASTES_ENSURES(flag(f) && cerastes_old_value(flag_on(f)) && flag_on(f) == cerastes_old_value(flag_on(f)))
{
  (void)f;
}

void flag_dispose(struct flag *f)
    CERASTES_REQUIRES(flag(f))
{
  CERASTES_UNFOLD(flag(f));
  free(f);
}

void flag_toggle(struct flag *f)
    CERASTES_REQUIRES(flag(f))
    CERASTES_ENSURES(flag(f) && flag_on(f) == !cerastes_old_value(flag_on(f)))
{
  CERASTES_UNFOLD(flag(f));
  f->on = !f->on;
  CERASTES_FOLD(flag(f));
}

int main(void)
{
  struct flag *f = create_flag(true);
  flag_was_set(f);
  flag_toggle(f);
  bool a = flag_get(f);
  CERASTES_CHECK(!a);
  flag_toggle(f);
  bool b = flag_get(f);
  CERASTES_CHECK(b);
  (void)a;
  (void)b;
  flag_dispose(f);
  return 0;
}
