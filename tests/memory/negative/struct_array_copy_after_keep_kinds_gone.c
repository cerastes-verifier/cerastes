// expect: error permission @ L67
// expect: error permission @ L76
// expect: error permission @ L85
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_kinds.c
// Pins: for each element kind one element of the member is given away whole before the copy and another one is kept in part: the least share is nothing and the copy fails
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

// each takes its cell whole and gives back the liveness cell only
void take_char(char *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void take_ptr(int **x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void take_bool(bool *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int copy_chars(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_char(&s->c[1]);
  take_char(&s->c[2]);
  struct B t = *s; // <- here
  return t.n;
}

int copy_ptrs(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_ptr(&s->p[0]);
  take_ptr(&s->p[1]);
  struct B t = *s; // <- here
  return t.n;
}

int copy_bools(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_bool(&s->b[0]);
  take_bool(&s->b[1]);
  struct B t = *s; // <- here
  return t.n;
}
