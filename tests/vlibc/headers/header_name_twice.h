// Read twice by tests/vlibc/negative/header_name_second_opening.c (record 0083 item 10): no include guard, and the
// include of <cerastes.h> is live the second time only (after header_name_set_second.h).
#ifdef SECOND
#define HEADER_NAME_MARK 1
#include <cerastes.h>
#endif
