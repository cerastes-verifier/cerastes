#include <cerastes.h>
int ga[4];
int f(long k)
{
  switch (k) {
    case &ga[3] - ga:
      return 1;
    default:
      return 0;
  }
}
