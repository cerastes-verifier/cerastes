#define Z 1
_Pragma("push_macro(\"Z\")")
#undef Z
#define Z 2
_Pragma("pop_macro(\"Z\")")
int r = Z;
