// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0063 items 3 and 9 and 0075 item 2 over the three character types: the three string-initialized forms for a global of each type (an unsized array, an exact fit, a longer one with zeros after the terminator), their values known in main, sizeof, a function that reads one under cerastes_reads
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static char c_unsized[] = "abc";
static char c_fit[4] = "abc";
static char c_short[6] = "abc";


static signed char s_unsized[] = "abc";
static signed char s_fit[4] = "abc";
static signed char s_short[6] = "abc";


static unsigned char u_unsized[] = "abc";
static unsigned char u_fit[4] = "abc";
static unsigned char u_short[6] = "abc";


int second_c(void)
    CERASTES_REQUIRES(cerastes_reads(c_fit))
    CERASTES_ENSURES(r, cerastes_reads(c_fit) && r == c_fit[1])
{
  return c_fit[1];
}


int second_s(void)
    CERASTES_REQUIRES(cerastes_reads(s_fit))
    CERASTES_ENSURES(r, cerastes_reads(s_fit) && r == s_fit[1])
{
  return s_fit[1];
}


int second_u(void)
    CERASTES_REQUIRES(cerastes_reads(u_fit))
    CERASTES_ENSURES(r, cerastes_reads(u_fit) && r == u_fit[1])
{
  return u_fit[1];
}

int main(void)
{
  CERASTES_CHECK(sizeof(c_unsized) == 4 && sizeof(c_fit) == 4 && sizeof(c_short) == 6);
  CERASTES_CHECK(c_unsized[0] == 97 && c_unsized[2] == 99 && c_unsized[3] == 0);
  CERASTES_CHECK(c_fit[1] == 98 && c_fit[3] == 0);
  CERASTES_CHECK(c_short[2] == 99 && c_short[3] == 0 && c_short[5] == 0);
  CERASTES_CHECK(s_unsized[0] == 97 && s_unsized[3] == 0 && s_fit[2] == 99 && s_short[4] == 0 && s_short[5] == 0);
  CERASTES_CHECK(u_unsized[1] == 98 && u_unsized[3] == 0 && u_fit[0] == 97 && u_short[3] == 0 && u_short[5] == 0);
  int a = second_c();
  int b = second_s();
  int c = second_u();
  CERASTES_CHECK(a == c_fit[1] && b == s_fit[1] && c == u_fit[1]);
  (void)c_unsized[0];
  (void)c_short[0];
  (void)s_unsized[0];
  (void)s_short[0];
  (void)u_unsized[0];
  (void)u_short[0];
  return a - a + b - b + c - c;
}
