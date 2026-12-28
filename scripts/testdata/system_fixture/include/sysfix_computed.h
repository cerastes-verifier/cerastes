/* The system fixture (record 0075 item 10 (l)): a constant that the front end computes without keeping what was written, in a system header
   (record 0084: a position outside the verified files excuses nothing that a verified function reads) */
#ifdef __cplusplus
struct sysfix_point { int x; int y; };
static constexpr sysfix_point sysfix_origin(1, 2);
#endif
