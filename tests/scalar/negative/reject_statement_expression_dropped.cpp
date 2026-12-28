// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L20
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0020, question 1611: a bound that holds a statement expression, supplied by a macro or with its `(` and `{` on two lines. The front end used to drop it; it keeps it now (EDG bug 0035), and the array-bound rule refuses it
#include <string_view>
#include <cerastes.h>

#define YIELD(x) ({ int q = x; q; })

int by_macro()
{
  return (int)sizeof(((int (*)[YIELD(3) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int split()
{
  // the report stands at the line of the brace
  // the `(` is above it
  return (int)sizeof(((int (*)[(  // <- here
      { int q = 3; q; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
}
