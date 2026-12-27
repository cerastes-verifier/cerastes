#include <cerastes.h>
#define MSG "abc"
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char s[] = MSG; const char* p = MSG; return s[0] + p[1];
}
int main() { return f(1); }
