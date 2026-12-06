// expect: error precondition @ L63
// mode: c23, c++20
// twin: tests/memory/pred_get_old_value_bool.c
// Pins: 0069 item 10 (a `bool` getter as a whole clause): `flag_was_set` needs the flag set; the caller made it false
// Pre-registered from record 0069 item 10, before any run; one error: `precondition` at the call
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

int main(void)
{
  struct flag *f = create_flag(false);
  flag_was_set(f);  // <- here
  flag_dispose(f);
  return 0;
}
