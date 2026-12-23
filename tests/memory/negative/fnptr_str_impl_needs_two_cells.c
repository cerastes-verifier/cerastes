// expect: error function-type:permission @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_str_impl_no_string.c
// Pins: an implementer that needs two cells where the type gives a string that may be empty (UNSURE: the row's category)
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

static int never(const char *, const char *)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}

static int only_a(const char *a, const char *)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && 0 <= r && r <= 1)
{
  return a[0] == 'x';
}

static int half(const char *a, const char *)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a) && 0 <= r && r <= 1)
{
  return a[0] == 0;
}

int use_never(void)
{
  compare_fn *c = never;
  return c("a", "b");
}

int use_range(void)
{
  compare_fn *d = only_a;  // <- here
  return d("a", "b");
}

int use_one_string(void)
{
  compare_fn *e = half;
  return e("a", "b");
}
