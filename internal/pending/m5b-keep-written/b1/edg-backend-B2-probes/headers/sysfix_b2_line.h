#define B2_S(x) #x
#define B2_S2(x, y) B2_S(x y)
#define B2_FL _Pragma(B2_S2(message, __LINE__))
B2_FL
