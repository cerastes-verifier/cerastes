// expect: rejected cerastes-return_local_address @ L14
// expect: rejected cerastes-return_local_address @ L20
// expect: frontend-warning returning_ptr_to_local_variable @ L14
// expect: frontend-warning returning_ptr_to_local_variable @ L20
// mode: c23, c++20
// twin: tests/memory/matrix_return_local_ok.c
// Pins: 0064 item 13 (Three dimensions: "Carried over as written": `return c[i][j];`) and item 5 with 0039 item 6 (matrix_return_local_address.c for a LOCAL MATRIX): returning a row or the address of a cell of a local cube is `return_local_address` at the return, one function per form, with the front end's own warning (returning_ptr_to_local_variable) on each line as it draws it at two dimensions
// Pre-registered from record 0064 item 13 (Three dimensions) and item 5, before any run: return_local_address at each return, and the warning rows that matrix_return_local_address.c has for its row and its cell forms
#include <cerastes.h>

int *row(void)
{
  int c[2][3][4] = {};
  return c[1][1];  // <- here
}

int *cell(void)
{
  int c[2][3][4] = {};
  return &c[1][2][3];  // <- here
}
