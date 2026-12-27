// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L19
// twin: tests/scalar/statement_expression_braced_lists.cpp
// Pins: record 0020, question 1611: a statement expression is refused also where the front end drops the bound that holds it: supplied by a macro, and with its `(` and `{` on two lines
#include <string_view>
#include <cerastes.h>

#define YIELD(x) ({ int q = x; q; })

int by_macro()
{
  return (int)sizeof(((int (*)[YIELD(3) + (int)std::string_view("").find('a') * 0])0)[0][0]);  // <- here
}

int split()
{
  // the report stands at the `(`
  // and the brace follows
  return (int)sizeof(((int (*)[(  // <- here
      { int q = 3; q; }) + (int)std::string_view("").find('a') * 0])0)[0][0]);
}
