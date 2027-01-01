// H26: a compound literal in the condition of a switch: the switch statement is its block (C23 6.8.4p3); read after it
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  switch ((p = &(int){7}) != 0) {
    default:
      break;
  }
  return *p - 7;
}
