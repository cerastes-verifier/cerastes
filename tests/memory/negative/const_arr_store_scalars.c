// expect: error permission @ L19
// expect: error permission @ L25
// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/const_arr_bool.c
// Pins: a store through a written cast into an element of a `bool` array and of an enumeration array, and into a pointer element
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const bool F[3] = {true, false};
static const enum color C[2] = {BLUE};

void flag(void)
{
  bool *e = (bool *)&F[1];
  *e = true;  // <- here
}

void hue(void)
{
  enum color *e = (enum color *)&C[1];
  *e = GREEN;  // <- here
}

static int x = 3;
static int *const Q[1] = {&x};

void pointer(void)
{
  int **s = (int **)&Q[0];
  *s = &x;  // <- here
}

int main(void)
{
  return F[0] && C[0] == BLUE ? 0 : 1;
}
