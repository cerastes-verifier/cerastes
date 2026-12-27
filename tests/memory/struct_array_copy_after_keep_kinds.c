// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5, the element kinds `char`, pointer and `bool`: after a callee kept part of one element's share of an array member, the whole structure is copied, and the copy reads what the source holds
// Pre-registered from record 0081 item 5 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  char c[3];
  int *p[2];
  bool b[2];
  int n;
};

// each keeps a share of its cell and gives the liveness cell back
void keep_char(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void keep_ptr(int *const *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void keep_bool(const bool *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int copy_chars(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_char(&s->c[1]);
  struct B t = *s;
  CERASTES_CHECK(t.c[1] == s->c[1]);
  return t.n;
}

int copy_ptrs(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_ptr(&s->p[1]);
  struct B t = *s;
  CERASTES_CHECK(t.n == s->n);
  return t.n;
}

int copy_bools(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_bool(&s->b[1]);
  struct B t = *s;
  CERASTES_CHECK(t.b[1] == s->b[1]);
  return t.n;
}
