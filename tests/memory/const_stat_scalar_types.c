// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: read-only blocks of `bool`, `char`, an enumeration, `long` and `unsigned`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const bool B = true;
static const char C = 'x';
static const enum color E = BLUE;
static const long L = 100000L;
static const unsigned U = 4000000000U;

static int get_bool(const bool *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static char get_char(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static enum color get_color(const enum color *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static long get_long(const long *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  int b = get_bool(&B);
  char c = get_char(&C);
  enum color e = get_color(&E);
  long l = get_long(&L);
  const unsigned *u = &U;
  CERASTES_CHECK(b == 1 && c == 'x' && e == BLUE && l == 100000L && *u == 4000000000U);
  CERASTES_CHECK(B && C == 'x' && E == BLUE);
  (void)b;
  (void)c;
  (void)e;
  (void)l;
  return *u > 0U ? 0 : 1;
}
