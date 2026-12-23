// expect: error precondition @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_str_member.c
// Pins: a null string callback in a member is refused where the function that calls it needs it non-null
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

static int first_diff(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1)
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0 && a[i] == b[i]) {
    i++;
  }
  return a[i] == b[i] ? 0 : 1;
}

struct ops {
  compare_fn *cmp;
};

static compare_fn *global_cmp = first_diff;

int run(const struct ops *o, const char *x)
    CERASTES_REQUIRES(cerastes_reads(*o) && o->cmp != NULL && cerastes_string(x))
    CERASTES_ENSURES(r, cerastes_reads(*o) && cerastes_string(x) && 0 <= r && r <= 1)
{
  return o->cmp(x, "abc");
}

int top(void)
{
  struct ops o = {NULL};
  char buf[4] = "xyz";
  int r = run(&o, buf);  // <- here
  CERASTES_CHECK(r <= 1);
  return r;
}

int main(void)
{
  int r = global_cmp("ab", "cd");
  CERASTES_CHECK(r <= 1);
  return r;
}
