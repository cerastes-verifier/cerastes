// expect: error permission @ L29
// expect: error permission @ L35
// expect: error permission @ L41
// mode: c23, c++20
// twin: tests/memory/const_arr_bool.c
// Pins: a callee keeps the share of one element of a `bool` array, of an enumeration array and of a pointer array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const bool F[3] = {true};
static const enum color C[3] = {BLUE};
static int x = 3;
static int *const Q[2] = {&x};

// Another unit defines them: each keeps the share it is given.
void keepb(const bool *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void keepc(const enum color *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void keepp(int *const *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int flag(void)
{
  keepb(&F[2]);
  return 0;  // <- here
}

int hue(void)
{
  keepc(&C[1]);
  return 0;  // <- here
}

int ptr(void)
{
  keepp(&Q[1]);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
