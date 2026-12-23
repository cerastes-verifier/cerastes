#include <cerastes.h>
enum color { RED, GREEN };
struct tab { enum color t[2]; };
int main(void)
{
  struct tab a[2] = {{{GREEN, RED}}, {{RED, RED}}};
  struct tab b = a[0];
  return b.t[0] == GREEN;
}
