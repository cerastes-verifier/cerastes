// H03: a compound literal in the condition of an if: the selection statement is a block (C23 6.8.4p3), the literal ends with the statement
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  if ((p = &(int){7}) != 0) {
  }
  return *p - 7;
}
