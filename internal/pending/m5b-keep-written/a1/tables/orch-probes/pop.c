#define M 1
#pragma push_macro("M")
#define M 2
#pragma pop_macro("M")
#define M 3
int x = M;
