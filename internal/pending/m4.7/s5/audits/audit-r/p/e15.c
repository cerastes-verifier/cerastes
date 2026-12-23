#include <cerastes.h>
#include <stddef.h>
enum color { RED, GREEN };
int main(void)
{
  [[cerastes::uninit]] enum color t[2];
  t[0] = RED;
  return t[0] == RED;
}
