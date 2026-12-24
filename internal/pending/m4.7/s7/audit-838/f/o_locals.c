#include <cerastes.h>
#include <string.h>
#include <vlibc/string.h>
struct strlen { int puts; int memmove; };
typedef int wcslen;
enum { stpcpy = 4 };
static int sum(int puts, int strchr)
    CERASTES_REQUIRES(0 <= puts && puts < 100 && 0 <= strchr && strchr < 100)
    CERASTES_ENSURES(r, r == puts + strchr + 6)
{
  int memmove = 2;
  wcslen bcmp = stpcpy;
  return puts + strchr + memmove + bcmp;
}
int main(void)
{
  struct strlen s = {1, 2};
  int v = sum(s.puts, s.memmove);
  CERASTES_CHECK(v == 9);
  return v == 9 ? 0 : 1;
}
