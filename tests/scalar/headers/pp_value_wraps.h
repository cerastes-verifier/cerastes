// A header of the program for tests/scalar/negative/pp_value_wraps_header.c (question 1021): the condition that wraps stands here.
#if ('a' << 25) < 0
#define PP_VALUE_WRAPS_V 2
#else
#define PP_VALUE_WRAPS_V 1
#endif
