// A system header (record 0075 item 10 (l): the fixture directory) that writes whole pragma
// operators with a macro for `_Pragma`: operator and operand stand in the header.
#define SF_OP _Pragma
SF_OP("GCC diagnostic push")
SF_OP("GCC diagnostic pop")
