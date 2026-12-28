// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1): a stack with its own count, cerastes_forall(nonneg, s->items, s->top) in requires and ensures (an ensures reads the count of the post-state: `keep_first` holds only so), push, pop, peek, a clause under the guard `s == NULL ||`, a caller with a local stack and one with a global
// Pre-registered from record 0082 item 8 (A1), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void push(struct stack *s, int v)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 4 && 0 <= v)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == cerastes_old(s->top) + 1)
    CERASTES_ENSURES(cerastes_forall(nonneg, s->items, s->top))
{
  s->items[s->top] = v;
  s->top = s->top + 1;
}

int pop(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 < s->top && s->top <= 4)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_owns(*s) && r >= 0 && s->top == cerastes_old(s->top) - 1 && 0 <= s->top && s->top < 4)
    CERASTES_ENSURES(cerastes_forall(nonneg, s->items, s->top))
{
  s->top = s->top - 1;
  return s->items[s->top];
}

int peek(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 < s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r >= 0)
{
  return s->items[s->top - 1];
}

int peek_or_zero(const struct stack *s)
    CERASTES_REQUIRES(s == NULL || (cerastes_reads(*s) && 0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top)))
    CERASTES_ENSURES(r, (s == NULL || cerastes_reads(*s)) && r >= 0)
{
  if (s == NULL || s->top == 0) {
    return 0;
  }
  return s->items[s->top - 1];
}

void keep_first(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->top == 2 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == 1 && cerastes_forall(nonneg, s->items, s->top))
{
  s->top = 1;
  s->items[1] = -1;
}

int use(void)
    CERASTES_ENSURES(r, r >= 0)
{
  struct stack s = {{0, 0, 0, 0}, 0};
  push(&s, 3);
  push(&s, 5);
  int a = pop(&s);
  int b = peek(&s);
  CERASTES_CHECK(b >= 0);
  (void)b;
  return a;
}

int use_null(void)
    CERASTES_ENSURES(r, r >= 0)
{
  return peek_or_zero(NULL);
}

struct stack shared;

void push_shared(void)
    CERASTES_REQUIRES(cerastes_owns(shared) && shared.top == 0)
    CERASTES_ENSURES(cerastes_owns(shared) && shared.top == 1)
{
  push(&shared, 1);
}
