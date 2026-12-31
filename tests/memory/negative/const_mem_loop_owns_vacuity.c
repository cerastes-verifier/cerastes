// expect: error check @ L44
// expect: error check @ L61
// expect: error check @ L73
// expect: error check @ L89
// expect: error check @ L102
// expect: error check @ L117
// expect: error check @ L136
// expect: error check @ L153
// expect: error check @ L169
// expect: error check @ L185
// expect: error check @ L207
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_local.c
// Pins: vacuity (`check(false)`) in the body of each shape of the both-mode positives, and after the loop of a local's and of a parameter's
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  int n;
};

struct rec {
  const int tag[2];
  long n;
};

static void of_local(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void after_local(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    i++;
  }
  CERASTES_CHECK(false);  // <- here
}

void of_param(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

void after_param(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
  CERASTES_CHECK(false);  // <- here
}

static void of_array(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct rec a = {{5, 6}, 0};
  struct rec *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->n = c->tag[1];
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void of_nested(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct outer a = {{1, 0}, 0};
  struct outer *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->in.count = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void of_loops(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= j && j <= n && 0 <= i && i < n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      c->count = j;
      CERASTES_CHECK(false);  // <- here
      j++;
    }
    i++;
  }
}

static void of_moving(void)
{
  struct item a = {1, 0};
  struct item b = {2, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    c->count = i;
    CERASTES_CHECK(false);  // <- here
    c = c == &a ? &b : &a;
    i++;
  }
}

static void of_two(struct item *p, struct item *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && cerastes_owns(*q) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    q->count = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void of_null(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = NULL;
  int i = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns(*c)) && (i == 0 ? c == NULL : c == &a) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c = &a;
    c->count = i;
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

static void touch(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  p->count = 0;
}

static void of_call(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    touch(c);
    CERASTES_CHECK(false);  // <- here
    i++;
  }
}

int main(void)
{
  struct item a = {1, 0};
  struct item b = {2, 0};
  of_local(3);
  after_local(3);
  of_param(&a, 3);
  after_param(&a, 3);
  of_array(3);
  of_nested(3);
  of_loops(3);
  of_moving();
  of_two(&a, &b, 3);
  of_null(3);
  of_call(3);
  return 0;
}
