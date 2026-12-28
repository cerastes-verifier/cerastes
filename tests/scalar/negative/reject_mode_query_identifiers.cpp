// expect: rejected cerastes-unsupported_expression @ L8
// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/mode_query_system_headers.cpp
// Pins: record 0020, question 1610: an identifier that only holds the words of a query of the mode of evaluation is refused on its own line (its own file: the driver checks the names only when no function of the file is refused)

int in_a_name()
{
  [[maybe_unused]] int was_constant_evaluated = 0;  // <- here
  return 0;
}

int is_constant_evaluated_here(int x);  // <- here
