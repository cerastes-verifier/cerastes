#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  int *q = NULL;
  int i = 0;
  do {
    int x = 5;
    q = &x;
    if (i == 0) {
      continue;
    }
    q = NULL;
  } while (0);
  if (q != NULL) {
    return *q;
  }
  return 0;
}
