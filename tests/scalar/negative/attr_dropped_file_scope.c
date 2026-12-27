// expect: rejected cerastes-unsupported_attribute @ L15
// expect: frontend-warning exp_declaration @ L15
// expect: rejected cerastes-unsupported_attribute @ L16
// expect: frontend-warning exp_declaration @ L16
// expect: rejected cerastes-unrecognized_attribute @ L17
// expect: frontend-warning exp_declaration @ L17
// expect: frontend-warning exp_declaration @ L18
// mode: c23
// c-only: a C++ front end rejects these at file scope (attr_dropped_file_scope_cpp.cpp holds the C++ form)
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment: an attribute-declaration at file scope leaves nothing in the IL; a compiler applies it (`omp::directive` a whole construct). Accepted, the program another compiler builds is not the one verified. The last line, `[[maybe_unused]];`, is on the list and is accepted: a refusal of it adds a report
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

__attribute__((constructor));
alignas(16);
[[omp::directive(parallel)]];
[[maybe_unused]];

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
