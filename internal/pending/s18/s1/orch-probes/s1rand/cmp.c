#include <cerastes.h>
#include <string.h>
enum neg { A = -1, B = 0 };
enum neg strcmp(const char *a, const char *b);

int main(void)
{
  enum neg r = strcmp("b", "a");
  CERASTES_CHECK(r == A || r == B);
  return 0;
}
