#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(x) STR(x)
unsigned long f(void)
{
  char b[sizeof(XSTR(cerastes_seq_len(s)))];
  return sizeof(b);
}
