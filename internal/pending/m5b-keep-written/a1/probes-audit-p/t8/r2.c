#define L (STR(a))
#define STR(x) #x
#define M L (
_Pragma M
int end;
