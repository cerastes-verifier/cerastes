// Own program (S10 corpus): behaviour the C standard leaves undefined at translation, which cerastes accepts: a
// function type with a qualifier (C23 6.7.4.1) and a tentative definition with internal linkage and an incomplete
// type (C23 6.9.3, the static one). gcc 16 and Apple clang 21 accept both and run the program.
#include <cerastes.h>
typedef int fun(void);
const fun f;
struct s;
static struct s a;
struct s { int x; };
int main(void)
{
  return 0;
}
