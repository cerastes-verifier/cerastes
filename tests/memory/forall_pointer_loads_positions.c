// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8, question 2239: what stays accepted in the positions that item 8 opens: an argument that loads through a pointer (`s->len`), and a function that reads elements through two pointer arguments without comparing the pointers
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-8), before its first run
#include <cerastes.h>

struct box {
  int len;
};

CERASTES_PURE bool below(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}

void contracts(const int *a, const int *b, const struct box *s, int c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && cerastes_reads(*s) && s->len == 2 && (cerastes_forall(below, a, b, s->len) || c > 0))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && cerastes_reads(*s) && s->len == 2 && (cerastes_forall(below, a, b, s->len) || c > 0))
{
  (void)a;
  (void)b;
  (void)s;
  (void)c;
}

void caller(void)
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  struct box s = {2};
  contracts(a, b, &s, 0);
  (void)a[0];
  (void)b[0];
}

void invariant_right_of_or(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && t->len == 2 && (c > 0 || cerastes_forall(below, a, b, t->len)))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

void invariant_arm(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && t->len == 2 && (c > 0 ? cerastes_forall(below, a, b, t->len) : 1))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

void invariant_left_of_or(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && t->len == 2 && (cerastes_forall(below, a, b, t->len) || c > 0))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

void do_once(int c)
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  CERASTES_INVARIANT(cerastes_forall(below, a, b, 2))
  do {
    (void)c;
  } while (0);
  (void)a[0];
  (void)b[0];
}

void check_right_of_or(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  CERASTES_CHECK(c > 0 || cerastes_forall(below, a, b, t->len));
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

void check_arm(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  CERASTES_CHECK(c > 0 ? cerastes_forall(below, a, b, t->len) : 1);
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

void check_left_of_or(const struct box *t, int c)
    CERASTES_REQUIRES(cerastes_reads(*t) && t->len == 2)
    CERASTES_ENSURES(cerastes_reads(*t))
{
  int a[2] = {1, 2};
  int b[2] = {3, 4};
  CERASTES_CHECK(cerastes_forall(below, a, b, t->len) || c > 0);
  (void)a[0];
  (void)b[0];
  (void)t;
  (void)c;
}

int main(void)
{
  struct box s = {2};
  caller();
  invariant_right_of_or(&s, 0);
  invariant_arm(&s, 0);
  invariant_left_of_or(&s, 0);
  do_once(0);
  check_right_of_or(&s, 0);
  check_arm(&s, 0);
  check_left_of_or(&s, 0);
  return 0;
}
