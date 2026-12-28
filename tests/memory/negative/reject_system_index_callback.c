// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L35
// c-only: in C++ the enumerator of this header is read by other rules; the `.cpp` files of question 2033 have the C++ forms
// twin: tests/memory/null_path_written_list.cpp
// Pins: question 2033: the reader of a `const` table of function pointers, with an enumerator of a system header as the index (`IPPROTO_TCP`, 6 for every
// compiler). Each claim is right, so only the refusal fails the test
#include <netinet/in.h>
#include <cerastes.h>

static int a1(int x)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

typedef int F(int);

static F* const holds_it[7] = {0, 0, 0, 0, 0, 0, a1};
static F* const holds_none[7] = {a1, a1, a1, a1, a1, a1, 0};

int a_function(void)
    CERASTES_ENSURES(r, r == 1)
{
  F* p = holds_it[IPPROTO_TCP];  // <- here
  if (p == 0)
  {
    return 0;
  }
  return 1;
}

int a_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  F* p = holds_none[IPPROTO_TCP];  // <- here
  if (p == 0)
  {
    return 1;
  }
  return 0;
}
