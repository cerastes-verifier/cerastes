// expect: error permission @ L54
// expect: error postcondition @ L56
// expect: error permission @ L61
// expect: error postcondition @ L63
// expect: error permission @ L68
// expect: error postcondition @ L70
// expect: error permission @ L75
// expect: error permission @ L75
// expect: error postcondition @ L77
// expect: error permission @ L81
// expect: error precondition @ L88
// expect: error permission @ L92
// expect: error postcondition @ L94
// expect: error lifetime @ L99
// expect: error precondition @ L99
// expect: error permission @ L109
// expect: error postcondition @ L112
// mode: c23, c++20
// twin: tests/memory/forall_member_unheld.c
// Pins: 0082 item 6 (F2), audit M finding 1: a quantifier over a member array in an `ensures` or a callee's `requires` whose array no atom of the clause holds gives the user's two
// errors, `permission` at the clause and `postcondition` or `precondition`, and no internal one: a structure parameter, a global structure, an element read at `i + 1`, a
// member behind a `pure` application, and a call; and where the method holds no permission on the element's field at all: a function with no `requires`, a caller that
// holds nothing, and a held sibling array of another type (re-read M-R, report 5 finding 1)
// Pre-registered from record 0082 item 6 (F2), after audit M
// Corrected after the first run: `caller_none` also reports `lifetime`, since a caller that holds nothing does not know that the object it passes is alive (the user's error, as re-read M-R's x2.c prints it)
#include <cerastes.h>
#include <stddef.h>

struct two {
  int a[4];
  int b[4];
};

struct two gs;

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool next_pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i + 1] > 0;
}

CERASTES_PURE int first_pos(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(pos_at, a, 4))
{
  return a[0];
}

int by_parameter(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(pos_at, p->a, 4)) // <- ensparam
{
  return 1; // <- retparam
}

int by_global(void)
    CERASTES_REQUIRES(cerastes_reads(gs))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(pos_at, gs.b, 4)) // <- ensglobal
{
  return 1; // <- retglobal
}

int by_next(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(next_pos, p->a, 3)) // <- ensnext
{
  return 1; // <- retnext
}

int by_application(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == 1 && first_pos(p->a) > 0) // <- ensapp
{
  return 1; // <- retapp
}

void needs(const struct two *p)
    CERASTES_REQUIRES(cerastes_forall(pos_at, p->a, 4)) // <- reqneeds
{
}

void caller(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  needs(p); // <- callneeds
}

int none_held(const struct two *p)
    CERASTES_ENSURES(r, r == 1 && cerastes_forall(pos_at, p->a, 4)) // <- none
{
  return 1; // <- noneret
}

void caller_none(const struct two *p)
{
  needs(p); // <- nonecall
}

struct mixed {
  int a[4];
  long b[4];
};

int sibling_other(struct mixed *p)
    CERASTES_REQUIRES(cerastes_owns(p->b))
    CERASTES_ENSURES(r, cerastes_owns(p->b) && r == 1 && cerastes_forall(pos_at, p->a, 4)) // <- sib
{
  p->b[0] = 1;
  return 1; // <- sibret
}
