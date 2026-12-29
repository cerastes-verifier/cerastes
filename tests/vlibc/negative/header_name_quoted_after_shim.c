// expect: rejected cerastes-verifier_header_name @ L8
// mode: c23, c++20
// Pins: record 0083 item 10: a quoted spelling counts only where the front end's file record says that this line opened the file; `<cerastes.h>` was already open behind `<stdlib.h>`, so `"cerastes.h"` opened nothing. Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_quoted_opens.c
#include <stdlib.h>
#include "cerastes.h"

#ifdef CERASTES_H  // <- here
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
