// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: a `#pragma weak` inside the argument of an annotation macro is read where the front end
// processes it, as one outside is.
#include <cerastes.h>

static int count(void)
{
  return 7;
}

int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7
#pragma weak pub = count  // <- here
  );
  return 0;
}
