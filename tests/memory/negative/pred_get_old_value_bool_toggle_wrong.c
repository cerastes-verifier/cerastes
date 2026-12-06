// expect: error postcondition @ L67
// mode: c23, c++20
// twin: tests/memory/pred_get_old_value_bool.c
// Pins: 0069 item 10 (a `bool` getter's entry value): `flag_toggle` always sets `true`, which is not the negation of the entry value `true`
// Pre-registered from record 0069 item 10, before any run; one error: `postcondition` at the closing brace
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
  f->on = true;
  CERASTES_FOLD(flag(f));
}  // <- here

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
